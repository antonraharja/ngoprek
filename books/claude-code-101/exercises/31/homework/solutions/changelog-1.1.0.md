## [1.1.0] - 2026-12-19

### Added

- `-trusted-proxy`: a comma-separated list of networks whose
  `X-Forwarded-For` header is used for the client address. Empty by
  default: no proxy is trusted.
- The number of search results is shown above the list.

### Fixed

- Behind a reverse proxy, the login limit and the security logs now use
  the client's address instead of the proxy's, when `-trusted-proxy` is
  set. This was a known issue in 1.0.0.
- The footer no longer overlaps the page links on small screens.

### Changed

- Updated `modernc.org/sqlite` to v1.64.1.
