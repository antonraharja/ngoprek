# 06. Setup

Before writing any Lua, four things need to be on the computer:

1. The book's files (so you can open the chapters and the example code).
2. The Lua interpreter (the program that runs `.lua` files).
3. A code editor.
4. A terminal where you type commands.

This chapter walks through all four on Windows 10 or 11.

## 1. Get the book files

Every chapter has matching code in the `exercises/` folder, and the
mini-projects live in `projects/`. To run any of it, the whole folder
needs to be on the computer.

There are two ways to get the folder. Use whichever your parent has
set up.

### Method A: copy from a USB stick or a shared cloud folder

Your parent gives you a folder called `Learning-Lua-Book-101` on a USB
stick, in OneDrive, or in another shared folder.

1. Copy the whole folder to **Documents**. The final path should look
   like `C:\Users\<your-name>\Documents\Learning-Lua-Book-101`.
2. Open it once in File Explorer and confirm it contains a `book`
   folder, a `book-src` folder, an `exercises` folder, and a
   `README.md` file.

### Method B: clone from GitHub with Git

If your parent has put the book on GitHub and given you the URL:

1. Install Git for Windows from <https://git-scm.com/download/win>.
   Accept all the defaults during install.
2. Open **PowerShell** (Windows key, type `PowerShell`, press Enter).
3. In PowerShell, change into your Documents folder:

        cd $HOME\Documents

4. Clone the repository (replace the URL with the one your parent
   gave you):

        git clone <the-url-your-parent-gave-you>

5. You now have a folder under `Documents` with the book's files.

Either way, when this chapter says "open the book's folder", it means
the folder you just placed in Documents.

## 2. Install the Lua interpreter

There is more than one way to install Lua on Windows. Pick **one** of the
two methods below. If the first one fails for any reason, try the second.

### Method A: winget (recommended)

Windows 10 and 11 ship with a tool called `winget` that installs software
from the command line. To use it:

1. Press the **Windows key**, type **`PowerShell`**, and open it.
2. In the PowerShell window, type:

        winget search lua

    A table appears listing packages whose name or description contains
    "lua". Look for a package called **Lua** published by **Lua.org** or
    **DEVCOM**. Copy the value in the **Id** column for that row.

3. Install that package with:

        winget install --id <paste-the-id-here>

    For example, if the Id is `DEVCOM.Lua`, the command is
    `winget install --id DEVCOM.Lua`.

4. Close PowerShell and open a new PowerShell window. This is important:
   the new window picks up the change to `PATH` that the installer made.
5. Verify the install:

        lua -v

    You should see a line that starts with `Lua 5.` followed by a version
    number. If you see that, Lua is installed. Skip to step 3.

::: warn
If `lua -v` prints `'lua' is not recognised as the name of a cmdlet,
function, script file, or operable program`, the installer did not add
Lua to `PATH`. Use Method B instead.
:::

### Method B: portable Lua from LuaBinaries

If `winget` did not work, install Lua manually:

1. Go to the LuaBinaries project page. Search the web for **LuaBinaries
   Windows x64** and open the SourceForge page.
2. Download the file for **Lua 5.4** ending in `Win64_bin.zip`.
3. Make a folder called `C:\lua` and extract the zip into it. The folder
   should now contain `lua54.exe`.
4. Rename `lua54.exe` to `lua.exe` (or leave it named `lua54.exe` and
   adjust later commands to match).
5. Add `C:\lua` to your `PATH`:
    - Press **Windows key**, type **`environment variables`**, and open
      **Edit the system environment variables**.
    - Click **Environment Variables...**.
    - Under **User variables**, select **Path** and click **Edit...**.
    - Click **New**, type `C:\lua`, click **OK** on each window.
6. Open a new PowerShell window and run `lua -v`. You should see the
   Lua version.

## 3. Install a code editor

Use **Visual Studio Code** (often just called *VS Code*). It is free,
runs on Windows, and is the same editor most professionals use.

1. Open <https://code.visualstudio.com> and download the installer.
2. Run the installer. On the **Select Additional Tasks** screen, tick
   **Add to PATH** and **Register Code as an editor for supported file
   types**.
3. Open VS Code after install finishes.
4. Install the Lua language extension:
    - Click the **Extensions** icon in the left bar (or press
      **Ctrl + Shift + X**).
    - Type **`lua`** in the search box.
    - Find the extension by **sumneko** (the publisher's name is shown
      under the title; it is sometimes listed as **Lua Language Server**).
    - Click **Install**.

This extension adds syntax colouring, autocomplete, and inline error
hints for `.lua` files.

## 4. The terminal

VS Code has a built in terminal. Open it with **Ctrl + `** (the backtick
key, usually under the `Esc` key).

The terminal is where you type `lua some-file.lua` to run a script. The
output of the script appears in the same terminal.

## 5. Verify everything works

Open VS Code. From the menu, choose **File → Open Folder...** and pick
the folder where you cloned this book. The folder tree appears on the
left.

In the file tree, expand `exercises/07/` and click `01-hello.lua`. The
file's contents appear in the editor.

Open the terminal (**Ctrl + `**) and type:

    lua exercises/07/01-hello.lua

You should see this line printed in the terminal:

    Hello, world!

If you do, every part of the setup is working. Move on to Chapter 7.

::: warn
If you see `cannot open exercises/07/01-hello.lua`, the terminal is
pointed at the wrong folder. Check the bottom left of VS Code: the
terminal should be opened *inside* the book's folder. If it is not,
close the terminal and re-open the folder with **File → Open Folder...**.
:::

## How the example code is organised

From here on, chapters will tell you to "open `exercises/...`" files. It
is worth knowing how that folder is laid out so you always know where to
look.

Every chapter that has code gets a matching folder under `exercises/`,
**numbered to match the chapter**: Chapter 7's code is in
`exercises/07/`, Chapter 20's is in `exercises/20/`, and so on. (Part 1
is all on paper, so the code begins at Chapter 7.) The mini-projects are
separate, in the `projects/` folder.

Inside each chapter's folder there are three kinds of file:

- **Example files** at the top level, like
  `exercises/08/01-comment-styles.lua`. These are the small programs the
  chapter's **Try this** boxes ask you to open and run.
- **A `homework/` folder** holding the starter file for each homework
  problem, like `exercises/08/homework/01-annotate.lua`.
- **A `homework/solutions/` folder** with a worked answer for every
  homework problem. Try the homework yourself first — the answers are
  there for when you get stuck or want to check your work.

So when Chapter 8 says "Open `exercises/08/homework/01-annotate.lua`",
that is the file at exactly that path inside the book folder you opened
in VS Code.

## What this chapter did not cover

- **Roblox Studio.** Roblox uses its own version of Lua called Luau, and
  scripts inside Roblox run inside Studio, not in the terminal. The
  final chapter of this book covers Studio. For now, everything runs
  with the regular `lua` interpreter.
- **Other editors.** Other editors work fine (Notepad++, Sublime Text,
  ZeroBrane Studio). The book assumes VS Code from this point on. If
  you use a different editor, the keyboard shortcuts will be different
  but the code is identical.
