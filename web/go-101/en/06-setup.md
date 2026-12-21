# 06. Setup

Before writing any Go, three things need to be on the computer:

1. **Go** itself: the program that compiles and runs `.go` files. This
   book needs **Go 1.25 or newer**.
2. **A code editor**, the program you write code in. This book uses
   Visual Studio Code.
3. **A terminal**, a window where you type commands instead of clicking.

This chapter sets up all three on **Windows 11** or **Ubuntu**. Where the
steps differ, each system gets its own paragraph, marked *Windows:* or
*Ubuntu:*. Follow the one for your computer and skip the other.

## 1. Open a terminal

You type the install commands into a terminal, so open one first.

- **Windows 11:** press the **Windows key**, type **`Terminal`**, and
  open the **Terminal** app. It runs **PowerShell**, the command language
  that comes with Windows.
- **Ubuntu:** press **Ctrl + Alt + T**. The terminal runs **bash**, the
  command language that comes with Ubuntu.

A line of text with a blinking cursor appears. That is the terminal
waiting for a command. To run a command from this book, type it (or copy
it with the copy button on the code block and paste it) and press
**Enter**.

## 2. Install Go

### Windows 11

Windows 11 comes with `winget`, a tool that installs programs from the
terminal. Type:

```bash
winget install --exact --id GoLang.Go
```

Two questions can appear on the way:

- The first time you use `winget`, it may ask
  `Do you agree to all the source agreements terms?`. Type `Y` and press
  **Enter**.
- Windows may open a window asking whether the app may make changes to
  your device. Click **Yes**.

Wait until `winget` says the install finished. Then **close the terminal
and open a new one**. A terminal only finds programs that were installed
before it was opened, so the old window cannot find `go` yet.

If the terminal says `'winget' is not recognized`, install Go by hand
instead: open <https://go.dev/dl/>, download the installer for
**Microsoft Windows** (the file name ends in `.msi`), run it, and keep
the default choices. Then open a new terminal.

### Ubuntu

On Ubuntu, programs are installed with `sudo`. `sudo` runs one command
as the administrator of the computer, so it asks for **your own login
password** first. Nothing appears on the screen while you type the
password, not even dots. That is normal: type it and press **Enter**.

Type these two commands, one after the other:

```bash
sudo apt update
sudo apt install golang-go
```

The first one fetches the current list of programs. The second one
installs Go. When it asks `Do you want to continue? [Y/n]`, press
**Enter**.

Ubuntu 26.04 LTS installs Go 1.26 this way. An older Ubuntu release
installs an older Go. If the version check in the next step shows a
version below 1.25, install a newer Go with `snap`, Ubuntu's other
installer:

```bash
sudo apt remove golang-go
sudo snap install go --classic
```

Then close the terminal and open a new one.

### Check the version

On either system, type:

```bash
go version
```

Ubuntu printed this.

Output:

    go version go1.26.8 linux/amd64

Your numbers can be different, and on Windows the line ends in
`windows/amd64` (or `windows/arm64`) instead of `linux/amd64`. Read the
number after `go1.`: it has to be **25 or higher**. `go1.26.8` and
`go1.25.1` are fine; `go1.24.5` is too old for this book.

::: warn
If the terminal cannot find Go, the message names `go` and says it is not
recognized or not found. On Windows it contains `'go' is not recognized`.
On Ubuntu it contains `go: command not found` or `Command 'go' not found`.
Close the terminal, open a new one, and try `go version` again. If it
still fails, run the install step again.
:::

## 3. Install VS Code

Use **Visual Studio Code** (*VS Code* for short). It is free and runs on
both Windows and Ubuntu.

Windows:

```bash
winget install --exact --id Microsoft.VisualStudioCode
```

Ubuntu:

```bash
sudo snap install code --classic
```

On Windows without `winget`, download the installer from
<https://code.visualstudio.com>, run it, and keep **Add to PATH** ticked.
On Ubuntu you can also open the **App Center**, search for
**Visual Studio Code**, and click **Install**.

Open VS Code from the Start menu (Windows) or the app list (Ubuntu). If VS
Code was already open while you installed Go, close it and open it again
so that it finds Go.

## 4. Install the Go extension

An **extension** adds features to VS Code. The Go extension teaches it
about Go:

1. Click the **Extensions** icon in the bar on the left (four small
   squares), or press **Ctrl + Shift + X**.
2. Type **`go`** in the search box.
3. Find the extension called **Go** published by **Go Team at Google**
   (the publisher's name is shown under the title).
4. Click **Install**.

The first time you open a `.go` file, a message may appear in the lower
right corner saying some Go tools are missing (often one called
`gopls`). Click **Install** or **Install All**. It needs an internet
connection and takes a minute or two. If no message appears, or you
closed it, install the tools yourself: press **Ctrl + Shift + P**, type
**`Go: Install/Update Tools`**, press **Enter**, tick every box, and
click **OK**.

With the extension, VS Code colours Go code, suggests names as you type,
and underlines mistakes in red. It also tidies a `.go` file each time you
save it: it fixes the indentation, and it can add or remove `import`
lines. Chapter 8 explains why that matters.

## 5. Make a working folder

All your Go files go in one **working folder**: `C:\Workspace\Go` on
Windows, `~/Workspace/Go` on Ubuntu. (`~` is the Ubuntu short name for
your home folder, such as `/home/keiko`.) Create it in the terminal.

Windows:

```bash
mkdir C:\Workspace\Go
```

Ubuntu:

```bash
mkdir -p ~/Workspace/Go
```

Now open the folder in VS Code:

1. Choose **File → Open Folder...**.
2. Go to the `Workspace` folder (on Windows it is on drive `C:`, on
   Ubuntu it is in your home folder), click the `Go` folder inside it
   once, and click **Select Folder** (Windows) or **Open** (Ubuntu).
3. VS Code asks **Do you trust the authors of the files in this
   folder?**. Click **Yes, I trust the authors**. The folder is yours, and
   if you answer no, VS Code turns off parts of the Go extension.

VS Code has its own terminal at the bottom of the window. Open it with
**Terminal → New Terminal** in the menu, or with the shortcut **Ctrl + `**
(the backtick key, under `Esc` on most keyboards). It runs PowerShell on
Windows and bash on Ubuntu, like the terminal you used above, and it
starts in the folder VS Code has open. From now on, "the terminal" in this
book means this one.

Check that it is in the working folder.

Windows:

```bash
Get-Location
```

Output:

    Path
    ----
    C:\Workspace\Go

Ubuntu:

```bash
pwd
```

Output:

    /home/keiko/Workspace/Go

On Ubuntu you see your own user name in place of `keiko`. Every command
in this book runs from this folder, unless a page says to `cd` into
another one.

## 6. Your first program

1. Press **Ctrl + N** to create a new, empty file.
2. Save it straight away with **Ctrl + S**. Name it `hello.go`, check
   that it goes into the `Go` folder, and click **Save**. Saving first
   tells VS Code that this is a Go file, so the Go extension helps from
   the first line.
3. Type the program:

```go
package main

import "fmt"

func main() {
	fmt.Println("Hello, world!")
}
```

While you type, VS Code adds the closing `}`, `)` or `"` for you as soon
as you type the opening one. Do not type the closing one a second time.
If you end up with two, delete one. Save again with **Ctrl + S**.

In the terminal, run the program:

```bash
go run hello.go
```

Output:

    Hello, world!

If you see that line, the whole setup is working.

## How the example code is organised

The book comes with example files, homework starters and solutions for
every chapter. The easiest way to get them is to download them all at
once:

1. Download [`go-101-files.zip`](../go-101-files.zip). Your browser saves
   it in your **Downloads** folder.
2. In the VS Code terminal, inside the working folder, unpack it with
   the command for your system.

Windows:

```bash
Expand-Archive $HOME\Downloads\go-101-files.zip -DestinationPath .
```

Ubuntu:

```bash
unzip ~/Downloads/go-101-files.zip
```

On Ubuntu, if the terminal says `Command 'unzip' not found`, install it
with `sudo apt install unzip` and run the `unzip` command again.

Your working folder now holds two folders, `exercises` and `projects`.
You see them in the **Explorer** panel on the left side of VS Code. Click
a folder there to open it, and click a file to open it in the editor.

Every chapter with code gets a matching folder under `exercises/`,
**numbered to match the chapter**: Chapter 7's code is in
`exercises/07/`, Chapter 20's is in `exercises/20/`, and so on. (Part 1
is all on paper and Chapter 6 is setup, so the code begins at Chapter 7.) The mini-projects are
separate, in `projects/`.

Each chapter's folder holds three kinds of file:

- **Example files** at the top level, like
  `exercises/08/01-comment-styles.go`. These are the small programs the
  chapter's **Try this** boxes ask you to run.
- **A `homework/` folder** with a starter file for each homework
  problem, like `exercises/08/homework/01-annotate.go`.
- **A `homework/solutions/` folder** with a worked answer for every
  homework problem. Try the homework yourself first — the answers are
  there for when you get stuck or want to check your work.

You can also browse the [exercise files](../exercises/) online and
download a single file. Save it in the same place inside your working
folder, for example `exercises/08/homework/01-annotate.go`. On Windows,
check the name after saving: Windows hides the end of file names by
default, and a file saved as `01-annotate.go.txt` still looks like
`01-annotate.go`. To see the full names, open **File Explorer** and turn
on **View → Show → File name extensions**.

::: note
Each file is a complete program with its own `func main`. `go run` with a
file name compiles only that file, so this causes no trouble. VS Code
looks at the whole folder, though, so it may underline `main` in red and
say `main redeclared in this block`. For these exercises you can ignore
that. If `go run` works, the file is fine.
:::

## What this chapter did not cover

- **The web.** Parts 9 and 10 of the book build web servers and small web
  apps. For now, everything runs as plain text programs in the terminal.
- **Modules.** Many Go guides start with `go mod init`. A single-file
  program run with `go run <file>` does not need it. Chapter 25 explains
  packages and modules.
- **Other editors.** Others work fine (for example GoLand, Sublime Text
  or Vim), but the book assumes VS Code from here on. With a different
  editor the keyboard shortcuts change, but the code is identical.
