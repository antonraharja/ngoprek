# Lua 101

A Lua 5.4 book for teenagers that ends with a bridge to Roblox scripting.

## Folder layout

    en/          English Markdown chapters + summary.md
    id/          Indonesian Markdown chapters + summary.md
    exercises/   Per-chapter runnable .lua files and solutions
    projects/    Mini-projects at the end of each part
    book.json    Title, languages, PDF name, subtitles

The build is described in the repository root `CLAUDE.md`. To build this book, run `./rebuild.sh lua-101` from the repository root.

## Running the exercises

The exercises are plain Lua 5.4 scripts. Each chapter's code lives in a folder numbered to match the chapter (`exercises/07/` is Chapter 7, and so on); inside are the example files, a `homework/` folder, and a `homework/solutions/` folder.

    lua exercises/07/01-hello.lua

See `en/06-setup.md` for how to install Lua on Windows and how the example code is organised.
