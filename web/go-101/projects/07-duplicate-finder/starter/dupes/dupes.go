// Package dupes finds files with the same content under a folder. It only
// reads files. It never changes, moves or deletes anything.
//
// It works in three steps:
//  1. Walk the folder and group the files by size. A file whose size no other
//     file has cannot have a twin, so it is never read.
//  2. Hash the files that share a size, with a pool of workers.
//  3. Files with the same size and the same hash are duplicates.
//
// This is the starter. The TODOs are in HashFile, hashAll and makeGroups.

package dupes

import (
	"context"
	"errors"
	"fmt"
	"io/fs"
	"path/filepath"
	"strings"
)

// Group is a set of files with identical content.
type Group struct {
	Size  int64    // the size of each file, in bytes
	Paths []string // sorted
}

// Wasted is the space the extra copies take up: every copy but one.
func (g Group) Wasted() int64 {
	return g.Size * int64(len(g.Paths)-1)
}

// Report is the result of Find.
type Report struct {
	Files   int     // files looked at, not counting empty ones
	Hashed  int     // files that shared a size with another file, and were read
	Groups  []Group // the most wasted space first
	Skipped []error // files and folders that could not be read
}

// Find looks for duplicate files under root, with the given number of workers
// hashing files at the same time. It stops early, and returns ctx.Err(), if
// ctx is done.
func Find(ctx context.Context, root string, workers int) (Report, error) {
	if workers < 1 {
		return Report{}, fmt.Errorf("workers must be at least 1, not %d", workers)
	}

	bySize, skipped, err := groupBySize(ctx, root)
	if err != nil {
		return Report{}, err
	}

	report := Report{Skipped: skipped}
	candidates := []string{}
	for _, paths := range bySize {
		report.Files = report.Files + len(paths)
		if len(paths) > 1 {
			candidates = append(candidates, paths...)
		}
	}
	report.Hashed = len(candidates)

	hashes, hashErrors := hashAll(ctx, candidates, workers)
	if ctx.Err() != nil {
		return Report{}, ctx.Err()
	}
	report.Skipped = append(report.Skipped, hashErrors...)

	report.Groups = makeGroups(bySize, hashes)
	return report, nil
}

// groupBySize walks root and returns the paths of its files grouped by size.
// Empty files are left out: they are all alike, and take no space. A file or
// folder that cannot be read is added to skipped, and the walk goes on. Only a
// problem with root itself, or a cancelled ctx, stops it.
func groupBySize(ctx context.Context, root string) (map[int64][]string, []error, error) {
	bySize := map[int64][]string{}
	skipped := []error{}

	walk := func(path string, d fs.DirEntry, err error) error {
		if ctx.Err() != nil {
			return ctx.Err()
		}
		if err != nil {
			if path == root {
				return err
			}
			skipped = append(skipped, err)
			return nil
		}
		if !d.Type().IsRegular() {
			return nil // a folder, or something that is not a plain file
		}

		info, err := d.Info()
		if err != nil {
			skipped = append(skipped, err)
			return nil
		}
		if info.Size() > 0 {
			bySize[info.Size()] = append(bySize[info.Size()], path)
		}
		return nil
	}

	err := filepath.WalkDir(root, walk)
	if err != nil {
		return nil, nil, err
	}
	return bySize, skipped, nil
}

// HashFile returns the SHA-256 hash of the file's content, as 64 hex digits.
func HashFile(path string) (string, error) {
	// TODO: open the file, and close it with defer. Make a hash with
	// sha256.New(), copy the file into it with io.Copy, and return
	// fmt.Sprintf("%x", h.Sum(nil)). Return any error, with context.
	return "", errors.New("TODO: HashFile is not written yet")
}

// hashResult is what a worker sends back for one path.
type hashResult struct {
	path string
	hash string
	err  error
}

// hashAll hashes the paths with a pool of workers. It returns a map from path
// to hash, and the errors for files it could not read. If ctx is done, it
// stops early, and the map is not complete.
func hashAll(ctx context.Context, paths []string, workers int) (map[string]string, []error) {
	// TODO: a worker pool, as in Chapter 38, with the given number of workers.
	//   - A goroutine sends each path on a jobs channel, and stops early if
	//     ctx is done (use select, as in Chapter 39a). Then it closes jobs.
	//   - Each worker takes paths from jobs, checks ctx.Err() first, calls
	//     HashFile, and sends a hashResult on a results channel.
	//   - Close results once every worker has finished.
	//   - Here, read every result: put the hash in the map, or the error in
	//     the slice.
	return map[string]string{}, []error{}
}

// makeGroups puts files with the same size and hash together, and keeps the
// groups with more than one file.
func makeGroups(bySize map[int64][]string, hashes map[string]string) []Group {
	// TODO: for each size, group its paths by their hash in a new map. A path
	// with no hash (it could not be read) is left out. Every hash with more
	// than one path is a Group: sort its paths with slices.Sort. Last, sort
	// the groups with slices.SortFunc and mostWastedFirst.
	return []Group{}
}

// mostWastedFirst sorts by wasted space, largest first. Groups that waste the
// same amount are sorted by their first path, so the order is always the same.
func mostWastedFirst(a Group, b Group) int {
	if a.Wasted() != b.Wasted() {
		if a.Wasted() > b.Wasted() {
			return -1
		}
		return 1
	}
	return strings.Compare(a.Paths[0], b.Paths[0])
}

// FormatSize returns a size in bytes as easy-to-read text, such as "512 bytes"
// or "1.5 KB". A KB here is 1024 bytes.
func FormatSize(n int64) string {
	const kb = 1024
	const mb = 1024 * kb
	const gb = 1024 * mb

	switch {
	case n == 1:
		return "1 byte"
	case n < kb:
		return fmt.Sprintf("%d bytes", n)
	case n < mb:
		return fmt.Sprintf("%.1f KB", float64(n)/kb)
	case n < gb:
		return fmt.Sprintf("%.1f MB", float64(n)/mb)
	default:
		return fmt.Sprintf("%.1f GB", float64(n)/gb)
	}
}
