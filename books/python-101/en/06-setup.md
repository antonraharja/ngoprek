# 06. Setup

Before writing any Python, three things need to be on the computer:

1. **Python** itself: the program that runs `.py` files. This book uses
   **Python 3.14**; a newer version works too.
2. **A code editor**, the program you write code in. This book uses
   Visual Studio Code.
3. **A terminal**, a window where you type commands instead of clicking.

This chapter sets up all three on **Windows 11** or **Ubuntu 26.04** (or
newer). Where the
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

## 2. Install Python

### Windows 11

On Windows, Python is installed with the **Python install manager** from
python.org. It installs Python and keeps it up to date, and it gives you
the commands `python` and `py`.

Windows 11 comes with `winget`, a tool that installs programs from the
terminal. Type:

```bash
winget install 9NQ7512CXL7T -e --accept-package-agreements --disable-interactivity
```

This is the command python.org gives. `9NQ7512CXL7T` is the ID of the
Python install manager in the Microsoft Store, and `-e` tells `winget` to
use exactly that ID. `--accept-package-agreements` accepts the Store's
license terms for the install manager, and `--disable-interactivity`
lets the install run without stopping for questions. The first time you
use `winget`, it may still ask
`Do you agree to all the source agreements terms?`. Type `Y` and press
**Enter**.

Wait until `winget` says the install finished. Then **close the terminal
and open a new one**. A terminal only finds programs that were installed
before it was opened, so the old window cannot find `python` yet.

In the new terminal, type:

```bash
python --version
```

The first time, the install manager may ask a few questions in the
terminal:

- When it asks whether to add a folder to `PATH` (the list of folders
  where Windows looks for commands) or whether to install the latest
  Python, type `Y` and press **Enter**.
- When it asks whether to view the online help, type `N` and press
  **Enter**.
- Any other question can be answered with **Enter** alone, which picks
  the default answer.

A Windows window may also ask whether to allow the app to make changes to
your device. Clicking **Yes** is fine. The install manager then downloads
Python, which can take a few minutes. When it is done, the version line appears (see
*Check the version* below).

If the terminal says `'winget' is not recognized`, install the install
manager by hand instead: open <https://www.python.org/downloads/>,
download **Python install manager**, run the downloaded file, and click
**Install**. Then open a new terminal and type `python --version`.

::: note
python.org also offers an older kind of installer, the separate
"Windows installer" for each Python version. It is being phased out: the
last version that gets one is Python 3.15. Use the install manager.
:::

### Ubuntu

Ubuntu comes with Python already installed. Its command is called
`python3`. This book writes `python` everywhere, so that the same command
works on Windows and Ubuntu. One small package makes `python` work on
Ubuntu too.

Programs are installed with `sudo`. `sudo` runs one command as the
administrator of the computer, so it asks for **your own login password**
first. Nothing appears on the screen while you type the password, not
even dots. That is normal: type it and press **Enter**.

Type these two commands, one after the other:

```bash
sudo apt update
sudo apt install python-is-python3
```

The first one fetches the current list of programs. The second one
installs `python-is-python3`, which makes the command `python` start
`python3`. If it asks `Do you want to continue? [Y/n]`, press **Enter**.

### Check the version

On either system, type:

```bash
python --version
```

Ubuntu 26.04 printed this.

Output:

```text
Python 3.14.4
```

Your numbers can be different. What matters is that the line starts with
`Python 3.` and the number after it is **14 or higher**.

On an older Ubuntu the number is lower: Ubuntu 24.04 comes with
Python 3.12. If yours is below 3.14, upgrade Ubuntu to 26.04 or newer
before you go on.

::: warn
If the terminal cannot find Python, the message names `python` and says
it is not recognized or not found.

On Windows it contains `'python' is not recognized` or
`Python was not found`. Close the terminal, open a new one, and try
`python --version` again. If it still fails, try `py --version`: `py` is
the other command the install manager provides. If `py` works and
`python` does not, press the **Windows key**, open
**Manage app execution aliases**, and check that the entries of the
Python install manager, such as **Python (default)**, are switched on.
Then open a new terminal. Until it works, you can type `py` wherever this book
writes `python`.

On Ubuntu it contains `Command 'python' not found`. Run
`sudo apt install python-is-python3` again and check that it finished
without an error.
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
Code was already open while you installed Python, close it and open it
again so that it finds Python.

## 4. Install the Python extension

An **extension** adds features to VS Code. The Python extension teaches
it about Python:

1. Click the **Extensions** icon in the bar on the left (four small
   squares), or press **Ctrl + Shift + X**.
2. Type **`python`** in the search box.
3. Find the extension called **Python** published by **Microsoft** (the
   publisher's name is shown under the title).
4. Click **Install**.

With the extension, VS Code colors Python code, suggests names as you
type, and underlines mistakes in red.

## 5. Make a working folder

All your Python files go in one **working folder**: `C:\Workspace\Python`
on Windows, `~/Workspace/Python` on Ubuntu. (`~` is the Ubuntu short name
for your home folder, such as `/home/keiko`.) Create it in the terminal.

Windows:

```bash
mkdir C:\Workspace\Python
```

Ubuntu:

```bash
mkdir -p ~/Workspace/Python
```

On Windows, `mkdir` prints a short table that names the new folder; that
is normal. On Ubuntu it prints nothing.

Now open the folder in VS Code:

1. Choose **File → Open Folder...**.
2. Go to the `Workspace` folder (on Windows it is on drive `C:`, on
   Ubuntu it is in your home folder), click the `Python` folder inside it
   once, and click **Select Folder** (Windows) or **Open** (Ubuntu).
3. VS Code asks **Do you trust the authors of the files in this
   folder?**. Click **Yes, I trust the authors**. The folder is yours, and
   if you answer no, VS Code turns off parts of the Python extension.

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

```text
Path
----
C:\Workspace\Python
```

Ubuntu:

```bash
pwd
```

Output:

```text
/home/keiko/Workspace/Python
```

On Ubuntu you see your own user name in place of `keiko`. Every command
in this book runs from this folder.

## 6. Your first program

1. Press **Ctrl + N** to create a new, empty file.
2. Save it straight away with **Ctrl + S**. Name it `hello.py`, check
   that it goes into the `Python` folder, and click **Save**. Saving first
   tells VS Code that this is a Python file, so the Python extension helps
   from the first line.
3. Type the program:

```python
print("Hello, world!")
```

VS Code adds the closing `)` or `"` for you. If you type it anyway, VS
Code steps over it. If you still end up with two, delete one.

4. Save again with **Ctrl + S**.

In the terminal, run the program:

```bash
python hello.py
```

Output:

```text
Hello, world!
```

If you see that line, the whole setup is working.

::: warn
**Save before you run.** The terminal runs the file as it is saved on the
disk, not what you see in the editor. A dot (●) next to the file name
at the top of the editor means there are unsaved changes. Press
**Ctrl + S** before every run, or turn on **File → Auto Save** so VS Code
saves for you.
:::

VS Code may also show a small ▷ (Run) button at the top right of the
editor. It runs the file too, but this book always uses the terminal
command, because it works the same everywhere.

::: try-this
Change `hello.py` so that it prints your own name, for example
`print("Hello, Keiko!")`. Save it and run `python hello.py` again.
:::

## 7. Get the example files

The book comes with example files, homework starters and solutions for
every chapter. The following chapters open them, so get them now. The
easiest way is to download them all at once: download
[`python-101-files.zip`](../python-101-files.zip). Your browser saves it
in your **Downloads** folder. Then unpack it into the working folder.

Windows: open **File Explorer**, go to **Downloads**, and move
`python-101-files.zip` into `C:\Workspace\Python` (drag it there, or cut
and paste it). Right-click the file in `C:\Workspace\Python` and choose
**Extract All...**. Windows suggests a new folder ending in
`\python-101-files`: delete that part, so the box says
`C:\Workspace\Python`, and click **Extract**.

Ubuntu: in the VS Code terminal, inside the working folder, type:

```bash
unzip ~/Downloads/python-101-files.zip
```

If the terminal says `Command 'unzip' not found`, install it with
`sudo apt install unzip` and run the `unzip` command again. You can also
open the **Files** app, right-click the zip file and choose **Extract**.
It makes one folder, `python-101-files`, with `exercises` and `projects`
inside it. Move those two folders into `~/Workspace/Python`.

Your working folder now holds two folders, `exercises` and `projects`
(plus `hello.py`). You see them in the **Explorer** panel on the left
side of VS Code. Click a folder there to open it, and click a file to open
it in the editor.

### How the example code is organized

Every chapter with code gets a matching folder under `exercises/`,
**numbered to match the chapter**: Chapter 7's code is in
`exercises/07/`, Chapter 20's is in `exercises/20/`, and so on. (Part 1
is all on paper, so the code begins at Chapter 7.) The mini-projects are
separate, in `projects/`.

Each chapter's folder holds three kinds of file:

- **Example files** at the top level, like
  `exercises/08/01-comment-styles.py`. These are the small programs the
  chapter's **Try this** boxes ask you to run.
- **A `homework/` folder** with a starter file for each homework
  problem, like `exercises/08/homework/01-annotate.py`.
- **A `homework/solutions/` folder** with a worked answer for every
  homework problem. Try the homework yourself first: the answers are
  there for when you get stuck or want to check your work.

Every command in the book is typed in the working folder, with the path
to the file, for example `python exercises/07/01-hello.py`.

You can also browse the [exercise files](../exercises/) online and save a
single file: right-click its link and choose **Save link as...**. Save it
in the same place inside your working folder, for example
`exercises/08/homework/01-annotate.py`. The name must end in `.py`. On
Windows, check the name after saving: Windows hides the end of file names
by default, and a file saved as `01-annotate.py.txt` still looks like
`01-annotate.py`. To see the full names, open **File Explorer** and turn
on **View → Show → File name extensions**.

## Python on its own: `>>>`

If you type `python` without a file name, Python starts in
**interactive mode**. It prints a line with its version number and then
shows a `>>>` prompt, where it waits for you to type one line of Python
at a time. It can be handy for trying things out, but this book does not
use it. If you land there by accident, type `exit()` and press **Enter**
to get back to the terminal.

## What this chapter did not cover

- **pygame.** The final part of the book uses pygame to make games with
  graphics. Chapter 31 installs it. For now, everything runs as plain
  text programs in the terminal.
- **Other editors.** Others work fine (for example IDLE or Sublime Text),
  but the book assumes VS Code from here on.
  With a different editor the keyboard shortcuts change, but the code is
  identical.

Next is [Chapter 7](07-hello-world.html), which looks at each part of
the `Hello, world!` program.
