# 02. Setup

You need three things: a C++ compiler, an editor, and a terminal. This
book uses g++ on Linux. On Windows, Linux runs inside **WSL2** (Windows
Subsystem for Linux). After step 1, the work is the same on both.
Steps 2 to 4 have short notes for Windows, and step 5 (the editor) and
step 6 (where the downloaded zip file is) have a separate part for it.

- **You use Linux:** start at step 2.
- **You use Windows 10 or 11:** start at step 1.

The three tools have separate jobs:

| Tool | Job | In this book |
|---|---|---|
| Compiler | turns your source code into a program | g++ |
| Editor | where you write and change the source code | VS Code |
| Terminal | where you type commands: compile, run, move between folders | bash, inside Ubuntu |

Many tutorials use an IDE (integrated development environment): one
large program that hides the compiler and the terminal behind
buttons. This book keeps them visible. You see
the exact command that compiles your program and every message the
compiler prints, and that makes errors much easier to understand.

Set aside about an hour. Most of it is waiting for downloads.

## 1. Windows only: install WSL2 and Ubuntu

**What WSL2 is.** WSL2 runs a real Linux system inside Windows, in a
small virtual machine that Windows manages for you. You do not start or
stop it yourself: it starts when you open the Ubuntu window. **Ubuntu**
is the Linux system this book uses. Inside it, the compiler, the
terminal and your files are Linux ones, exactly as on a computer that
runs only Linux. That is why the rest of this chapter, and the whole
book, is the same on both.

WSL2 needs Windows 10 version 2004 or later, or Windows 11. Windows
Update brings older Windows 10 versions up to date.

1. Press the **Windows key**, type **`PowerShell`**, choose **Run as
   administrator**, and answer **Yes**.
2. Type this command and press **Enter**:

   ```powershell
   wsl --install
   ```

   It turns on WSL2 and downloads **Ubuntu**, a Linux system.

3. Restart the computer when it finishes.
4. Open **Ubuntu** from the Start menu. The first time, it asks you to
   create a Linux username and password. Use a short lowercase name
   without spaces, for example `budi`.

The password does not appear while you type it. That is normal. Type it
anyway and press **Enter**. This Linux username and password are
separate from your Windows account. Choose a password you will
remember: Ubuntu asks for it whenever a command installs software.

::: warn
If the install stops with a message about virtualization, it is turned
off in the computer's BIOS/UEFI settings. Look for **Intel
Virtualization Technology**, **VT-x** or **SVM Mode**, turn it on, and
run `wsl --install` again. Searching for your computer's model and
"enable virtualization" usually finds the steps.
:::

To see which Linux systems are installed and which WSL version each
uses, type this in PowerShell:

    wsl -l -v

The `VERSION` column must say `2` for Ubuntu. Three more commands are
useful in PowerShell when something goes wrong:

| Command | What it does |
|---|---|
| `wsl --update` | update WSL itself |
| `wsl --shutdown` | stop every running Linux system; the next Ubuntu window starts it again |
| `wsl --list --online` | list the Linux systems you can install |

From here on, type every command in the Ubuntu window, not in
PowerShell. The two look alike, but they are different programs. The
Ubuntu prompt ends in `$` and shows your Linux name, like
`budi@laptop:~$`. The PowerShell prompt starts with `PS`.

### Files in Windows and in Linux

Ubuntu has its own files, separate from the Windows ones. The two can
still reach each other:

- **From Ubuntu to Windows:** the C: drive appears as the folder
  `/mnt/c`. Your Windows Downloads folder is
  `/mnt/c/Users/<name>/Downloads`, where `<name>` is your Windows user
  name. If you do not know it, `ls /mnt/c/Users` lists the user
  folders.
- **From Windows to Ubuntu:** in File Explorer, type
  `\\wsl$\Ubuntu` in the address bar. Your Linux home folder is
  `\\wsl$\Ubuntu\home\budi`, with your own Linux name. File Explorer
  may also show a **Linux** entry in its left pane that leads to the
  same place. If `wsl -l -v` lists Ubuntu under another name, such as
  `Ubuntu-24.04`, use that name in the path. Newer versions of Windows
  also accept `\\wsl.localhost\` in place of `\\wsl$\`.

Your work belongs in the Linux files, as step 4 explains. Windows can
reach them, but it is slower, and so is Linux reaching the Windows
files. Keep each side's files on its own side, and copy across when you
need to.

The folder for this book is `~/Workspace/cpp` in Ubuntu. In File
Explorer that is `\\wsl$\Ubuntu\home\budi\Workspace\cpp`. If you keep
other projects in `C:\Workspace`, do not put this one there: everything
in this book is compiled and run in Ubuntu, so its folder lives on the
Linux side.

## 2. Install the tools

In this book, commands are in blocks that you can copy and paste as they
are. Commands are the one thing to copy: C++ code that you write
yourself is better typed, as the [start page](index.html) explains.
What the terminal prints back follows under **Output:**. What you
type into a program that is already running, such as gdb, is under
**Input:**.

On Linux, open a terminal. On Ubuntu, **Ctrl + Alt + T** opens one. On
Windows, use the Ubuntu window from step 1.

A terminal is a window for typing commands; step 3 explains it. For
now: it shows a short line ending in `$`, such as `budi@laptop:~$`,
called the **prompt**, and waits. Copy one line of a command block,
paste it into the terminal, and press **Enter**. Wait until the prompt
comes back before you paste the next line.

How to paste depends on the terminal:

- **Linux terminals and Windows Terminal** (the default on Windows 11
  version 22H2 and later):
  **Ctrl + Shift + V**. Plain Ctrl + V does not paste in most Linux
  terminals.
- **The Ubuntu window on Windows 10 and older Windows 11**, which opens
  in the old console window: **right-click** pastes. Ctrl + Shift + V works only after you
  turn on **Use Ctrl+Shift+C/V as Copy/Paste** in the window's
  **Properties** (right-click the title bar).

On Ubuntu, including WSL2, and on Debian:

```bash
sudo apt update
sudo apt install build-essential gdb cmake unzip
```

`sudo` runs a command as administrator and asks for your Linux
password. `apt` is Ubuntu's package manager: it downloads software from
Ubuntu's servers and installs it.

- `apt update` downloads the current list of packages. It installs
  nothing. Run it first, or `apt` may look for versions that no longer
  exist on the server.
- `apt install` installs the packages named after it, plus everything
  they need. It shows what it is about to install and asks
  `Do you want to continue? [Y/n]`. Press **Enter** to accept.

The packages:

| Package | What it contains | Used from |
|---|---|---|
| `build-essential` | g++, the C compiler gcc, `make`, and the files the compiler needs to build programs | Chapter 3 |
| `gdb` | the debugger | Chapter 24 |
| `cmake` | a build tool for larger programs | Chapter 29 |
| `unzip` | unpacks `.zip` files | this chapter |

::: note
On other Linux systems the package names differ:

| System | Command |
|---|---|
| Fedora | `sudo dnf install gcc-c++ libasan libubsan make gdb cmake unzip` |
| Arch Linux | `sudo pacman -S base-devel gdb cmake unzip` |
:::

### Check the versions

Now check the version of the compiler:

```bash
g++ --version
```

Output:

    g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
    Copyright (C) 2025 Free Software Foundation, Inc.
    This is free software; see the source for copying conditions.  There is NO
    warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

The first line ends with a version number such as `13.3.0` or `15.2.0`.
Yours may differ from the one shown here. The book's outputs were made
with g++ 15.2.

::: warn
You need version **13 or later**. Older versions do not have
`std::format`, which this book uses from Chapter 8. Ubuntu 24.04 and
later have a new enough version.

- **WSL2 with an older Ubuntu:** run `wsl --install -d Ubuntu-24.04` in
  PowerShell. Open **Ubuntu 24.04** from the Start menu, create the
  Linux user as in step 1, and use that window from then on. To make it
  the one that `wsl` starts, run `wsl --set-default Ubuntu-24.04` in
  PowerShell. Its name is `Ubuntu-24.04`, so use that name in File
  Explorer paths, and the corner of VS Code (step 5) shows
  **WSL: Ubuntu-24.04**.
- **A computer that runs Ubuntu 22.04:** it comes with g++ 11. The
  simplest fix is to upgrade the system to Ubuntu 24.04. The upgrade
  downloads a lot, asks several questions and restarts the computer at
  the end:

  ```bash
  sudo do-release-upgrade
  ```

  If you cannot upgrade, install g++ 13 from the Ubuntu toolchain PPA,
  an extra package source kept by Ubuntu developers, and make it the
  `g++` command. `add-apt-repository` asks you to press **Enter** to
  continue.

  ```bash
  sudo add-apt-repository ppa:ubuntu-toolchain-r/test
  sudo apt update
  sudo apt install g++-13
  sudo update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-13 100
  ```

  After that, `g++ --version` shows 13, and every command in the book,
  CMake in Chapter 29 included, works as shown.
:::

To see which Ubuntu you have:

```bash
grep PRETTY_NAME /etc/os-release
```

Output:

    PRETTY_NAME="Ubuntu 26.04.1 LTS"

`grep` prints the lines of a file that contain a given text. Here it
prints the line of `/etc/os-release` that holds the system's name.

Any release from 24.04 on is fine. For 22.04, see the warning above.

::: note
gdb is needed from Chapter 24 and CMake from Chapter 29. You can check
them now or when you get there. They have the same `--version` option.
Adding `| head -1` shows only the first line of what a command prints:

```bash
gdb --version | head -1
```

Output:

    GNU gdb (Ubuntu 17.1-2ubuntu1) 17.1

```bash
cmake --version | head -1
```

Output:

    cmake version 4.2.3
:::

### When a command is missing

If you type a command that is not installed, bash answers with
`command not found`. On Ubuntu it often adds which package contains it
and the `sudo apt install` line that installs it. Check the spelling
first, then install the package it names.

To check whether a command is installed, and where, use `command -v`.
It prints the command's location, or nothing if it is not installed:

```bash
command -v g++
```

Output:

    /usr/bin/g++

If `g++` is missing after the install above, the install did not
finish. Run the two `apt` commands again and read the last lines they
print: a failed install ends with a line starting with `E:`.

## 3. The terminal

The terminal is a window where you type commands and a program called
the **shell** carries them out. Ubuntu's shell is **bash**. Each command
is a line: a name, then options and file names separated by spaces.
Press **Enter** to run it.

The shell always has a **current folder**, the folder you are in.
Commands look for files there unless you name another folder. Your
**home folder** is where your own files live. It is
`/home/` followed by your Linux name, and `~` is short for it.

A few commands are enough:

| Command | What it does |
|---|---|
| `pwd` | show the folder you are in |
| `ls` | list the files here |
| `cd name` | go into the folder `name` |
| `cd ..` | go up one folder |
| `cd ~` | go to your home folder |
| `mkdir name` | make a folder |
| `cp from to` | copy the file `from` to a new file `to` |

A path that starts with `/` is **absolute**: it starts at the top of
the file system and means the same thing from any folder. Any other
path is **relative** to the current folder. `exercises/03/01-hello.cpp`
means "in the current folder, go into `exercises`, then `03`, then
take `01-hello.cpp`". It only works if the current folder contains
`exercises`, which is why every session starts in the same folder.

Two names are special in every folder: `.` is the folder itself, and
`..` is the folder above it.

Press **Tab** to complete a file name and **Up** to bring back the last
command. Both save a lot of typing. Tab also catches mistakes: if it
does not complete a name, that name does not exist where you are
looking.

| Key | What it does |
|---|---|
| **Tab** | complete a command or file name |
| **Up**, **Down** | go through earlier commands |
| **Ctrl + C** | stop the program that is running |
| **Ctrl + L** | clear the screen |

::: warn
**Ctrl + C** in a terminal does not copy. It stops the running
program. In Linux terminals and Windows Terminal, copy is
**Ctrl + Shift + C** and paste is **Ctrl + Shift + V**. In the old
console window, select the text and right-click to copy,
and right-click again to paste, unless you turned on Ctrl + Shift + C/V
in its Properties (step 2).
:::

## 4. Your working folder

Keep all the work for this book in one folder, `Workspace/cpp` in
your home folder. `Workspace` holds one folder per subject you learn:

```bash
mkdir -p ~/Workspace/cpp
cd ~/Workspace/cpp
```

`-p` makes `mkdir` create `Workspace` too if it does not exist yet, and
not complain when the folder already exists, so the two lines are safe
to run again.

Start every session with `cd ~/Workspace/cpp`. Check where you are with
`pwd`:

```bash
pwd
```

Output:

    /home/budi/Workspace/cpp

The book's machine has the Linux user `budi`. Your path shows your own
name.

::: note
On WSL2, keep this folder in your Linux home folder as shown, not under
`/mnt/c`. Compiling on the Windows drive is much slower. To see the
folder in File Explorer, type `explorer.exe .` inside it.
:::

## 5. Install an editor

The book assumes **Visual Studio Code**, but any text editor works.

- **On Linux:** install it from <https://code.visualstudio.com> or your
  software centre.
- **On Windows:** install the Windows version, with **Add to PATH**
  ticked. Open it, go to **Extensions** (Ctrl + Shift + X), and install
  **WSL** by Microsoft. Then close VS Code and the Ubuntu window, and
  open a new Ubuntu window.

On Windows, VS Code is a Windows program, but it can work inside
Ubuntu. The **WSL** extension makes the window show and edit the Linux
files, and its terminal runs in Ubuntu. The first time you open a
Linux folder this way, VS Code installs a small server part inside
Ubuntu, which takes a moment.

On both systems, open your working folder from the terminal:

```bash
cd ~/Workspace/cpp
code .
```

The `.` is the current folder, so `code .` opens the folder you are in.

On WSL2 the bottom left corner of VS Code now shows **WSL: Ubuntu**.
Install the **C/C++** extension by Microsoft in this window. It adds
colours, completion and error marks.

The error marks need one setting. Unless told otherwise, the extension
checks your code as C++17, the standard g++ uses when no `-std` option
is given, so it puts red marks under C++20 code that g++ compiles
without a complaint, such as the `std::format` used from Chapter 8.
Press **Ctrl + ,** (comma) to
open the settings, type `cppStandard` in the search box, and choose
`c++20` under **C_Cpp > Default: Cpp Standard**.

Even then, the marks in the editor are only hints. What counts is what
g++ prints in the terminal.

If the corner does not show **WSL: Ubuntu**, VS Code opened the folder
as a Windows folder. Close it and open it again with `code .` from the
Ubuntu window.

Open the terminal inside VS Code with **Terminal > New Terminal** in
the menu, or with **Ctrl + backtick** (on most keyboards the key under
`Esc`). It starts in `~/Workspace/cpp`. You can now edit a file in
the top part of the window and compile it in the bottom part.

::: warn
Save before you compile. The compiler reads the file on disk, not what
is on your screen. VS Code marks an unsaved file with a dot on its tab.
**Ctrl + S** saves; **File > Auto Save** saves every change for you.
:::

::: note
The extension adds a play button that compiles the file. Do not use it
with this book. It has its own settings, so you would miss warnings that
the book relies on.
:::

## 6. Get the example files

Download [`cpp-101-files.zip`](../cpp-101-files.zip) and unpack it in
the working folder. On Linux:

```bash
cd ~/Workspace/cpp
unzip ~/Downloads/cpp-101-files.zip
```

When the system language of Ubuntu is not English, the downloads
folder has another name, for example `~/Unduhan` in Indonesian. Use
that name instead of `Downloads` in the command.

On WSL2 the file is in your Windows Downloads folder:

```bash
cd ~/Workspace/cpp
unzip "/mnt/c/Users/<name>/Downloads/cpp-101-files.zip"
```

Replace `<name>`, together with the `<` and `>`, with your Windows user
name. The quotes keep the path in one piece if the name has a space in
it. Tab can type the name for you: type `unzip "/mnt/c/Users/`, press
**Tab** twice to list the user folders, type the first letters of yours
and press **Tab** again, then add `Downloads/cpp-101-files.zip"`.

You now have two folders:

```bash
ls
```

Output:

    exercises  projects

- `exercises` has one folder per chapter, named by its number: the
  examples of Chapter 3 are in `exercises/03`. Inside each one,
  `homework/` has a starter file for each problem and
  `homework/solutions/` has the answers.
- `projects/` holds the project at the end of each part.

The folders start at `03`, because Chapters 1 and 2 have no code. Here
is what one chapter's folder looks like:

```bash
ls exercises/03
```

Output:

    01-hello.cpp          04-exit-code.cpp       07-raw-lines.cpp
    02-several-lines.cpp  05-layout.cpp          08-endl.cpp
    03-escapes.cpp        06-unknown-escape.cpp  homework

```bash
ls exercises/03/homework
```

Output:

    01-introduce-yourself.cpp  03-receipt.cpp        solutions
    02-quote.cpp               04-one-statement.cpp

If `unzip` says it cannot find the file, the path is wrong. Type the
path up to `Downloads/` and press **Tab** twice: the shell lists what
is in that folder, and you can see the exact name of the zip file.

::: warn
You do the homework in the starter files inside `exercises/`. If you
download the zip again later, for example for a newer version of the
book, and unpack it in the same folder, unzip asks before it replaces a
file that is already there:

    replace exercises/03/01-hello.cpp? [y]es, [n]o, [A]ll, [N]one, [r]ename:

Answer `N` (capital N, for None). It keeps every file you already have
and adds only the new ones. `A` replaces all of them, and your homework
is gone.
:::

## 7. Check that it works

Compile and run the first example:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o hello exercises/03/01-hello.cpp
./hello
```

Output:

    Hello, world!

If you see `Hello, world!`, the setup is finished. When g++ finds
nothing wrong it prints nothing.

The command has these parts:

| Part | Meaning |
|---|---|
| `g++` | the compiler |
| `-std=c++20` | use the C++20 standard |
| `-Wall -Wextra -pedantic` | turn on warnings |
| `-o hello` | name the program `hello` |
| `exercises/03/01-hello.cpp` | the source file |

`./hello` means "the program `hello` in this folder". The `./` is
needed because the shell does not look in the current folder for
commands. It looks in a fixed list of system folders, such as
`/usr/bin`, which is where `g++` is. Writing `./` tells it exactly where
the program is.

The compiler created a new file, `hello`, next to the folders:

```bash
ls
```

Output:

    exercises  hello  projects

If you compile from the wrong folder, the relative path does not lead
to the file, and g++ says so:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o hello exercise/03/01-hello.cpp
```

Output:

    cc1plus: fatal error: exercise/03/01-hello.cpp: No such file or directory
    compilation terminated.

Here the folder name was typed wrong: `exercise` instead of
`exercises`. The same message appears if you are not in `~/Workspace/cpp`.
Run `pwd`, then use Tab to complete the file name.

Use the same options for every program. To save typing, you can give them
a short name. Run these two commands once:

```bash
echo "alias g20='g++ -std=c++20 -Wall -Wextra -pedantic'" >> ~/.bashrc
source ~/.bashrc
```

`~/.bashrc` is a file that bash reads every time a terminal opens. The
first command adds a line to its end. The second makes the current
terminal read it again, so you do not have to open a new one.

After that, `g20 -o hello exercises/03/01-hello.cpp` does the same as
the long command. The book always shows the long form.

## If something does not work

| What you see | Usual cause | What to do |
|---|---|---|
| `g++: command not found` | the tools are not installed | run the two `apt` commands from step 2 |
| `No such file or directory` from g++ | wrong folder, or a typing mistake in the file name | `pwd`, then complete the name with Tab |
| `code: command not found` on WSL2 | VS Code was installed without **Add to PATH**, or the Ubuntu window is older than the install | open a new Ubuntu window; if that does not help, install VS Code again with **Add to PATH** ticked |
| `unzip: command not found` | `unzip` is not installed | `sudo apt install unzip` |
| The program prints old text | the file was not saved, or not compiled again | save, compile, run |
| `extended character “ is not valid in an identifier` | curly quotes `“ ”` in code copied from a document, chat or web page | type the quotes again in VS Code; see Chapter 4 |
| Red marks in VS Code under code that g++ compiles | the C/C++ extension is not set to C++20 | set **C_Cpp > Default: Cpp Standard** to `c++20` (step 5) |

The next chapter explains the program itself.
