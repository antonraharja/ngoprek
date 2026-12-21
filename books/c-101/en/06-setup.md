# 06. Setup

Before writing any C, three things need to be on the computer:

1. A C compiler (the program that turns `.c` files into programs you can
   run). This book uses **GCC**.
2. A code editor.
3. A terminal for typing commands.

This chapter sets up all three on Windows 10 or 11.

The compiler does not run directly on Windows. It runs in **WSL2**
(Windows Subsystem for Linux), a feature of Windows that runs a real
Linux system inside Windows, next to your other programs. The Linux
system this book uses is **Ubuntu**. GCC is installed in Ubuntu, your C
programs are compiled and run there, and you type the commands in an
Ubuntu terminal window. The editor stays a normal Windows program that
opens the files inside Ubuntu. The setup has four steps: install WSL2
and Ubuntu, install GCC in Ubuntu, learn a few terminal commands, then
install the editor.

## 1. Install WSL2 and Ubuntu

WSL2 needs Windows 10 version 2004 or later (build 19041 or later), or
Windows 11. To check, press **Windows key + R**, type **`winver`** and
press **Enter**. The window that opens shows the version and the build
number.

1. Press the **Windows key** and type **`PowerShell`**. In the list on
   the right, choose **Run as administrator**, and answer **Yes** when
   Windows asks whether to allow it.
2. Type this command and press **Enter**:

        wsl --install

    This turns on the WSL2 feature and downloads **Ubuntu**, the default
    distribution `wsl --install` installs. It takes a few minutes.

3. When it finishes, restart the computer.
4. After the restart, an Ubuntu window may open by itself to finish the
   install. If it does not, press the **Windows key**, type
   **`Ubuntu`**, and open it.
5. The first launch asks you to create a Linux user: first a username,
   then a password, typed twice. Use a short lowercase username with no
   spaces, for example `budi`. This account belongs to Ubuntu only. It
   does not have to match your Windows name or password.

::: warn
While you type the password, nothing appears on the screen: no letters,
no dots. This is normal for Linux terminals. Type it and press
**Enter**. Remember it: Ubuntu asks for it whenever you install
software.
:::

When the prompt appears, Ubuntu is ready. It looks like this, with your
username and your computer's name:

    budi@LAPTOP:~$

::: warn
If `wsl --install` or the first launch of Ubuntu stops with a message
that mentions virtualization, the processor's virtualization support is
turned off. It is switched on in the computer's BIOS/UEFI settings,
where it is usually called **Intel Virtualization Technology (VT-x)**,
**Intel VT**, or **SVM Mode** on AMD processors. How to open those
settings depends on the computer's maker; search for your model's name
and "enable virtualization". After turning it on, run `wsl --install`
again.
:::

## 2. Install GCC

Ubuntu installs software with `apt`, its package manager. Everything
from here on is typed in the Ubuntu window, not in PowerShell.

In this book, commands for the Ubuntu terminal are in blocks that you
can copy and paste as they are. What the terminal prints back follows
under **Output:**. What you type into a program that is already running
is under **Input:**.

1. Update Ubuntu's list of available packages:

    ```bash
    sudo apt update
    ```

    `sudo` runs a command as administrator. The first time, it asks
    `[sudo] password for budi:`. Type the Linux password from step 1
    (again, it does not show) and press **Enter**.

2. Install GCC:

    ```bash
    sudo apt install build-essential
    ```

    `build-essential` is a package that brings GCC, `make`, and the
    files C programs need to compile. `apt` lists what it is about to
    install and asks `Do you want to continue? [Y/n]`. Press **Enter**
    to accept. It downloads and installs everything, which takes a
    minute or two.

3. Verify the install:

    ```bash
    gcc --version
    ```

    You should see a few lines. The first starts with `gcc (Ubuntu`,
    followed by the version number. Then check `make`, which Chapter 40
    uses:

    ```bash
    make --version
    ```

    The first line starts with `GNU Make`. If you see both, GCC is
    installed.

::: warn
If `gcc --version` prints `Command 'gcc' not found` or
`gcc: command not found`, the `build-essential` package is not
installed. Run the two commands of this step again and check for error
messages at the end of the `apt` output.
:::

## 3. The terminal

The Ubuntu window is a terminal running **bash**, the program that
reads your commands. Open it at any time from the Start menu by typing
**`Ubuntu`**. A few commands are enough for this book:

- `pwd` prints the folder you are in ("print working directory").
- `ls` lists the files in the current folder.
- `cd name` moves into the folder `name`; `cd ..` moves up one level.
- `mkdir name` creates a new folder called `name`.
- `cd ~` goes back to your home folder. `~` is short for it.

Your **home folder** is `/home/budi` (with your username). Linux writes
folder paths with forward slashes, `/`, where Windows uses `\`.

Try them:

```bash
cd ~
pwd
```

Output:

    /home/budi

The terminal is where you compile a program with `gcc` and then run it;
its output appears in the same window.

## 4. Your working folder

All the C work in this book happens in one folder, `c-work`, in your
home folder. Create it and move into it:

```bash
mkdir ~/c-work
cd ~/c-work
pwd
```

Output:

    /home/budi/c-work

`mkdir` is needed only once. From now on, start each session with
`cd ~/c-work`.

This folder is inside the Linux file system, not on drive `C:`. To see
it from Windows, open File Explorer at `\\wsl$\Ubuntu\home\budi`, or type
this in the Ubuntu terminal while inside the folder:

```bash
explorer.exe .
```

The `.` means "the current folder". Windows can read and copy files
there like in any other folder.

Ubuntu can also reach your Windows drives: drive `C:` is
`/mnt/c`, so your Windows Downloads folder is
`/mnt/c/Users/<name>/Downloads`, where `<name>` is your Windows user
name. That is useful for copying files in.

::: note
Keep your C files in `~/c-work`, not in a folder under `/mnt/c`. Linux
programs reach files on the Windows drive through a slower path, and
compiling there takes noticeably longer.
:::

## 5. Install a code editor

Use **Visual Studio Code** (*VS Code* for short). It is free, runs on
Windows, and is the same editor most professionals use. It is installed
on Windows, and its **WSL** extension lets it open and edit the files
in Ubuntu.

1. Open <https://code.visualstudio.com> and download the Windows
   installer.
2. Run it. On the **Select Additional Tasks** screen, tick **Add to
   PATH** and **Register Code as an editor for supported file types**.
3. Open VS Code once the install finishes and install the WSL
   extension:
    - Click the **Extensions** icon in the left bar (or press
      **Ctrl + Shift + X**).
    - Type **`wsl`** in the search box.
    - Find the extension called **WSL** published by **Microsoft** (the
      publisher's name is shown under the title).
    - Click **Install**.
4. Close VS Code. Close the Ubuntu window too, and open a new one, so
   that it sees the `code` command.
5. In the new Ubuntu window, open your working folder in VS Code:

    ```bash
    cd ~/c-work
    code .
    ```

    The first time, Ubuntu downloads a small server part of VS Code,
    which takes a moment. VS Code then opens with `c-work` in the file
    list on the left, and the bottom left corner shows **WSL: Ubuntu**.
    That label means VS Code is working on the files inside Ubuntu.

6. Install the C language extension in this window:
    - Open **Extensions** again and type **`c/c++`** in the search box.
    - Find the extension called **C/C++** published by **Microsoft**.
    - Click **Install** (the button may read **Install in WSL:
      Ubuntu**). Extensions for code are installed on the Ubuntu side,
      separately from the WSL extension.

This adds syntax colouring, autocomplete, and inline error hints for
`.c` files. It does not compile your programs. You do that yourself in
the terminal, with the command this book gives.

::: warn
If `code .` prints `code: command not found`, Ubuntu cannot find VS
Code. Check that VS Code is installed on Windows with **Add to PATH**
ticked (run the installer again if you are not sure), then close every
Ubuntu window and open a new one. A window that was already open does
not see the change.
:::

::: note
The C/C++ extension may add a play button with **Run C/C++ File** to the
top right of the editor. Do not use it for this book. It compiles with
its own settings, which are not the ones the book uses, so you may see
different warnings or none at all.
:::

VS Code also has a built in terminal. Open it with **Ctrl + `** (the
backtick key, usually under `Esc`). In a window opened with `code .`, it
is a bash terminal in Ubuntu that starts in `~/c-work`, so you can use
it instead of the separate Ubuntu window.

## 6. Verify everything works

1. In the VS Code window from step 5, press **Ctrl + N** to create a new
   file.
2. Type:

        #include <stdio.h>

        int main(void) {
            printf("Hello, world!\n");
            return 0;
        }

3. Save it as `hello.c` in `c-work` (**Ctrl + S**; the save dialog
   starts in `/home/budi/c-work`).
4. Open the terminal (**Ctrl + `**) and type:

    ```bash
    gcc -std=c17 -Wall -Wextra -pedantic -o hello hello.c
    ```

    If GCC finds nothing wrong, it prints nothing and the prompt comes
    back. A new file, `hello`, appears in the folder:

    ```bash
    ls
    ```

    Output:

        hello  hello.c

5. Run the new program:

    ```bash
    ./hello
    ```

    Output:

        Hello, world!

If you see `Hello, world!`, the whole setup is working. `./` means "the
program in this folder"; without it, bash does not look in the current
folder. Chapter 7 explains what each part of that command and that
program does.

## How the example code is organised

All exercise files are in the **Exercises** section of this book —
browse them online or download any file to run it locally.

To get every file at once, download [`c-101-files.zip`](../c-101-files.zip)
in your Windows browser. It lands in your Windows Downloads folder.
Copy it into `c-work` and unpack it there. `unzip` is not installed in
Ubuntu by default, so install it first (once):

```bash
sudo apt install unzip
cd ~/c-work
cp /mnt/c/Users/<name>/Downloads/c-101-files.zip .
unzip c-101-files.zip
```

Replace `<name>` with your Windows user name. Your `c-work` folder now
holds `exercises/` and `projects/`.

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

When a chapter says "open `exercises/08/homework/01-annotate.c`", the
file is already there if you unpacked the zip. To get a single file
instead, find it in the Exercises section, download it, and copy it from
Downloads into the same path inside `c-work`, creating the folders
first if needed:

```bash
mkdir -p ~/c-work/exercises/08/homework
cp /mnt/c/Users/<name>/Downloads/01-annotate.c ~/c-work/exercises/08/homework/
```

(`-p` makes `mkdir` create every missing folder on the path, and say
nothing if they already exist.) Run every command from the `c-work`
folder, which is where the VS Code terminal starts.

The comment at the top of each file gives the command that compiles it,
for example:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -o hello exercises/07/01-hello.c
./hello
```

::: note
Each file is a complete program with its own `main`. `gcc` compiles only
the file you name, so this causes no trouble. The programs it makes land
in `c-work`, named after whatever follows `-o`. Compiling again with the
same name replaces the old program. You can delete them at any time;
the `.c` file is the one that matters.
:::

## What this chapter did not cover

- **Other compilers.** Microsoft's Visual Studio comes with its own C
  compiler, MSVC, and Clang is another common one. GCC can also run
  directly on Windows, through MSYS2. All of these work, but their
  commands, options and messages differ from what this book shows. This
  book uses GCC in WSL2 throughout.
- **Build tools.** Larger C programs are built with a tool such as
  `make` instead of a typed `gcc` command. `build-essential` already
  installed it; Chapter 40 covers it. Until then, every program is one
  command.
- **Linux and macOS.** On a computer that runs Linux directly, skip
  step 1 and install GCC with the system's package manager (on Ubuntu,
  the same `apt` commands as step 2). On macOS, `xcode-select --install`
  installs a compiler that answers to `gcc` (it is Clang underneath).
  The commands in the book are the same; the compiler messages may be
  worded differently.
- **Other editors.** Others work fine, but the book assumes VS Code from
  here on. With a different editor the keyboard shortcuts change, but
  the code is identical. A Windows editor without WSL support can still
  open the files through `\\wsl$\Ubuntu\home\<user>`.
