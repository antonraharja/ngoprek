# 02. Setup

You need three things: a C++ compiler, an editor, and a terminal. This
book uses g++ on Linux. On Windows, Linux runs inside **WSL2** (Windows
Subsystem for Linux), and everything after step 1 is the same.

- **You use Linux:** start at step 2.
- **You use Windows 10 or 11:** start at step 1.

## 1. Windows only: install WSL2 and Ubuntu

1. Press the **Windows key**, type **`PowerShell`**, choose **Run as
   administrator**, and answer **Yes**.
2. Type this command and press **Enter**:

        wsl --install

    It turns on WSL2 and downloads **Ubuntu**, a Linux system.

3. Restart the computer when it finishes.
4. Open **Ubuntu** from the Start menu. The first time, it asks you to
   create a Linux username and password. Use a short lowercase name
   without spaces, for example `budi`.

The password does not appear while you type it. That is normal.

::: warn
If the install stops with a message about virtualization, it is turned
off in the computer's BIOS/UEFI settings. Look for **Intel
Virtualization Technology**, **VT-x** or **SVM Mode**, turn it on, and
run `wsl --install` again. Searching for your computer's model and
"enable virtualization" usually finds the steps.
:::

From here on, type every command in the Ubuntu window, not in
PowerShell.

## 2. Install the tools

In this book a line starting with `$ ` is a command to type. The `$`
stands for the prompt, so do not type it. Lines without it are what the
terminal prints back.

On Ubuntu, including WSL2, and on Debian:

    $ sudo apt update
    $ sudo apt install build-essential gdb cmake unzip

`sudo` runs a command as administrator and asks for your Linux
password.

On other Linux systems the package names differ:

| System | Command |
|---|---|
| Fedora | `sudo dnf install gcc-c++ libasan libubsan make gdb cmake unzip` |
| Arch Linux | `sudo pacman -S base-devel gdb cmake unzip` |

`g++` is the compiler. `gdb` (Chapter 24) and `cmake` (Chapter 29) are
used later.

Now check the version of the compiler:

    $ g++ --version

The first line ends with a version number such as `13.3.0` or `15.2.0`.

::: warn
You need version **13 or later**. Older versions do not have
`std::format`, which this book uses from Chapter 8. Ubuntu 24.04 and
later have a new enough version. If WSL2 gave you an older Ubuntu, run
`wsl --install -d Ubuntu-24.04` in PowerShell and use that one.
:::

## 3. The terminal

A few commands are enough:

| Command | What it does |
|---|---|
| `pwd` | show the folder you are in |
| `ls` | list the files here |
| `cd name` | go into the folder `name` |
| `cd ..` | go up one folder |
| `cd ~` | go to your home folder |
| `mkdir name` | make a folder |

Press **Tab** to complete a file name and **Up** to bring back the last
command. Both save a lot of typing.

## 4. Your working folder

Keep all the work for this book in one folder:

    $ mkdir ~/cpp-work
    $ cd ~/cpp-work

Start every session with `cd ~/cpp-work`.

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

On both systems, open your working folder from the terminal:

    $ cd ~/cpp-work
    $ code .

On WSL2 the bottom left corner of VS Code now shows **WSL: Ubuntu**.
Install the **C/C++** extension by Microsoft in this window. It adds
colours, completion and error marks.

Open the terminal inside VS Code with **Ctrl + backtick** (the
key under `Esc`). It starts in `cpp-work`.

::: note
The extension adds a play button that compiles the file. Do not use it
with this book. It has its own settings, so you would miss warnings that
the book relies on.
:::

## 6. Get the example files

Download [`cpp-101-files.zip`](../cpp-101-files.zip) and unpack it in
the working folder. On Linux:

    $ cd ~/cpp-work
    $ unzip ~/Downloads/cpp-101-files.zip

On WSL2 the file is in your Windows Downloads folder. Replace `<name>`
with your Windows user name:

    $ cd ~/cpp-work
    $ unzip /mnt/c/Users/<name>/Downloads/cpp-101-files.zip

You now have two folders:

- `exercises/NN/` holds the examples of chapter NN. Inside it,
  `homework/` has a starter file for each problem and
  `homework/solutions/` has the answers.
- `projects/` holds the project at the end of each part.

## 7. Check that it works

Compile and run the first example:

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o hello exercises/03/01-hello.cpp
    $ ./hello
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

`./hello` means "the program `hello` in this folder".

Use the same options for every program. To save typing, you can give them
a short name. Run these two commands once:

    $ echo "alias g20='g++ -std=c++20 -Wall -Wextra -pedantic'" >> ~/.bashrc
    $ source ~/.bashrc

After that, `g20 -o hello exercises/03/01-hello.cpp` does the same as
the long command. The book always shows the long form.

The next chapter explains the program itself.
