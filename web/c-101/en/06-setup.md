# 06. Setup

Before writing any C, three things need to be on the computer:

1. A C compiler (the program that turns `.c` files into programs you can
   run). This book uses **GCC**.
2. A code editor.
3. A terminal for typing commands.

This chapter sets up all three on Windows 10 or 11.

On Windows, GCC comes from **MSYS2**, a collection of tools that brings
GCC and other programs from the Linux world to Windows. The setup has
three steps: install MSYS2, use it to install GCC, then tell Windows
where GCC is so you can use it from any terminal.

## 1. Install MSYS2

There is more than one way to install MSYS2. Pick **one** of the two
methods below. If the first fails, try the second.

### Method A: winget

Windows 10 and 11 ship with `winget`, a tool that installs software from
the command line. To use it:

1. Press the **Windows key**, type **`PowerShell`**, and open it.
2. Type:

        winget search MSYS2

    A table appears listing packages whose name or description matches.
    Look for the package called **MSYS2**. Copy the value in the **Id**
    column for that row (it will look something like `MSYS2.MSYS2`).

3. Install it with:

        winget install --id <paste-the-id-here>

    For example, if the Id is `MSYS2.MSYS2`, the command is
    `winget install --id MSYS2.MSYS2`.

4. When it finishes, open **File Explorer** and check that the folder
   `C:\msys64` exists. That is where MSYS2 lives. If it is there, skip
   to step 2.

### Method B: download from msys2.org

If `winget` did not work, install MSYS2 manually:

1. Go to <https://www.msys2.org/> and download the installer (the file
   name starts with `msys2-x86_64-` and ends in `.exe`).
2. Run the downloaded installer.
3. Keep the default installation folder, `C:\msys64`, and click through
   to the end.
4. If the last screen offers to run MSYS2 now, you can untick it. The
   next step opens the right window by name.

::: note
The rest of this book assumes MSYS2 is in `C:\msys64`. If you installed
it somewhere else, use your folder wherever the book writes
`C:\msys64`.
:::

## 2. Install GCC

MSYS2 installs packages with its own command, `pacman`, which runs in an
MSYS2 terminal, not in PowerShell.

1. Press the **Windows key**, type **`MSYS2 UCRT64`**, and open it. A
   terminal window opens with a prompt ending in `$`.
2. Type this command and press **Enter**:

        pacman -S mingw-w64-ucrt-x86_64-gcc

3. `pacman` lists what it is about to install and asks
   `Proceed with installation? [Y/n]`. Press **Enter** to accept. It
   downloads and installs GCC, which takes a minute or two.
4. Close the MSYS2 window when the prompt comes back. You will not need
   it again for this book.

::: warn
Type the package name exactly: `mingw-w64-ucrt-x86_64-gcc`. MSYS2 has
several environments, and each has its own GCC. The Start menu shows
entries such as **MSYS2 MSYS** and **MSYS2 MINGW64** next to
**MSYS2 UCRT64**. This book uses UCRT64. A different package name puts
GCC in a different folder, and the next step will not find it.
:::

## 3. Add GCC to PATH

`PATH` is a list of folders where Windows looks for programs when you
type a command. GCC is now in `C:\msys64\ucrt64\bin`, which is not on
that list yet, so PowerShell cannot find it. To add it:

1. Press the **Windows key**, type **`environment`**, and choose
   **Edit environment variables for your account**.
2. In the top box, **User variables**, select the line **Path** and
   click **Edit...**.
3. Click **New** and type:

        C:\msys64\ucrt64\bin

4. Click **OK** in this window, then **OK** in the window behind it.
5. Close every open PowerShell window, then open a new one. A window
   that was already open keeps the old `PATH`.
6. Verify the install:

        gcc --version

    You should see a few lines. The first starts with `gcc.exe (` and
    contains `Built by MSYS2 project`, followed by the version number.
    If you see that, GCC is installed.

::: warn
If `gcc --version` prints `'gcc' is not recognized as the name of a
cmdlet, function, script file, or operable program`, PowerShell cannot
find GCC. Check that you opened a new window. Then open the folder
`C:\msys64\ucrt64\bin` in File Explorer and check that `gcc.exe` is in
it. If it is not, repeat step 2 and check the package name. If it is,
open the **Path** list again and check the line you added for typing
mistakes.
:::

## 4. Install a code editor

Use **Visual Studio Code** (*VS Code* for short). It is free, runs on
Windows, and is the same editor most professionals use.

1. Open <https://code.visualstudio.com> and download the installer.
2. Run it. On the **Select Additional Tasks** screen, tick **Add to
   PATH** and **Register Code as an editor for supported file types**.
3. Open VS Code once the install finishes. If VS Code was already open
   while you changed `PATH`, close it completely and open it again so its
   terminal sees GCC.
4. Install the C language extension:
    - Click the **Extensions** icon in the left bar (or press
      **Ctrl + Shift + X**).
    - Type **`c/c++`** in the search box.
    - Find the extension called **C/C++** published by **Microsoft**
      (the publisher's name is shown under the title).
    - Click **Install**.

This adds syntax colouring, autocomplete, and inline error hints for
`.c` files. It does not compile your programs. You do that yourself in
the terminal, with the command this book gives.

::: note
The extension may add a play button with **Run C/C++ File** to the top
right of the editor. Do not use it for this book. It compiles with its
own settings, which are not the ones the book uses, so you may see
different warnings or none at all.
:::

## 5. The terminal

VS Code has a built in terminal. Open it with **Ctrl + `** (the backtick
key, usually under `Esc`). On Windows it runs PowerShell, so everything
from step 3 works there too.

This is where you compile a program with `gcc` and then run it; its
output appears in the same terminal.

## 6. Verify everything works

Open VS Code and create a working folder:

1. Choose **File → Open Folder...**, click **New Folder**, name it
   `c-work`, click **Select Folder**.
2. Press **Ctrl + N** to create a new file.
3. Type:

        #include <stdio.h>

        int main(void) {
            printf("Hello, world!\n");
            return 0;
        }

4. Save it as `hello.c` inside the folder (**Ctrl + S**).
5. Open the terminal (**Ctrl + `**) and type:

        gcc -std=c17 -Wall -Wextra -pedantic -o hello hello.c

    If GCC finds nothing wrong, it prints nothing and the prompt comes
    back. A new file, `hello.exe`, appears in the folder.

6. Run the new program:

        .\hello.exe

You should see:

    Hello, world!

If you do, the whole setup is working. Chapter 7 explains what each part
of that command and that program does.

## How the example code is organised

All exercise files are in the **Exercises** section of this book —
browse them online or download any file to run it locally.

To get every file at once, download [`c-101-files.zip`](../c-101-files.zip), save it in your
`c-work` folder, and type this in the VS Code terminal:

    Expand-Archive c-101-files.zip -DestinationPath .

Your `c-work` folder now holds `exercises/` and `projects/`.

Every chapter with code gets a matching folder under `exercises/`,
**numbered to match the chapter**: Chapter 7's code is in
`exercises/07/`, Chapter 8's is in `exercises/08/`, and so on. (Part 1
is all on paper, so the code begins at Chapter 7.) The mini-projects are
separate, in `projects/`.

Each chapter's folder holds three kinds of file:

- **Example files** at the top level, like
  `exercises/08/01-comment-styles.c`. These are the small programs the
  chapter's **Try this** boxes ask you to run.
- **A `homework/` folder** with a starter file for each homework
  problem, like `exercises/08/homework/01-annotate.c`.
- **A `homework/solutions/` folder** with a worked answer for every
  homework problem. Try the homework yourself first — the answers are
  there for when you get stuck or want to check your work.

When a chapter says "open `exercises/08/homework/01-annotate.c`",
find that file in the Exercises section, download it, and save it in
the same path inside your `c-work` folder. Run every command from the
`c-work` folder, which is where the VS Code terminal starts.

The comment at the top of each file gives the command that compiles it,
for example:

    gcc -std=c17 -Wall -Wextra -pedantic -o hello exercises/07/01-hello.c
    .\hello.exe

::: note
Each file is a complete program with its own `main`. `gcc` compiles only
the file you name, so this causes no trouble. The `.exe` files it makes
land in `c-work`, named after whatever follows `-o`. Compiling again with
the same name replaces the old `.exe`. You can delete them at any time;
the `.c` file is the one that matters.
:::

## What this chapter did not cover

- **Other compilers.** Microsoft's Visual Studio comes with its own C
  compiler, MSVC, and Clang is another common one. Both work, but their
  commands, options and messages differ from GCC's. This book uses GCC
  throughout.
- **Build tools.** Larger C programs are built with a tool such as
  `make` instead of a typed `gcc` command. Chapter 40 covers it. Until
  then, every program is one command.
- **Linux and macOS.** On Linux, install GCC with the system's package
  manager. On macOS, `xcode-select --install` installs a compiler that
  answers to `gcc` (it is Clang underneath). The `gcc` command is the
  same; run the program with `./hello` instead of `.\hello.exe`.
- **Other editors.** Others work fine (Notepad++, Sublime Text), but the
  book assumes VS Code from here on. With a different editor the keyboard
  shortcuts change, but the code is identical.
