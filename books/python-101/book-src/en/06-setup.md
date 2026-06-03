# 06. Setup

Before writing any Python, four things need to be on the computer:

1. The book's files (the chapters and the example code).
2. The Python interpreter (the program that runs `.py` files).
3. A code editor.
4. A terminal for typing commands.

This chapter sets up all four on Windows 10 or 11.

## 1. Get the book files

Every chapter has matching code in `exercises/`, and the mini-projects
live in `projects/`. To run any of it, the whole folder needs to be on
the computer.

There are two ways to get it. Use whichever your parent set up.

### Method A: copy from a USB stick or a shared cloud folder

Your parent gives you a folder called `Learning-Python-Book-101` on a USB
stick, in OneDrive, or another shared folder.

1. Copy the whole folder to **Documents**. The final path should look
   like `C:\Users\<your-name>\Documents\Learning-Python-Book-101`.
2. Open it in File Explorer and confirm it contains a `book` folder, a
   `book-src` folder, an `exercises` folder, and a `README.md` file.

### Method B: clone from GitHub with Git

If your parent put the book on GitHub and gave you the URL:

1. Install Git for Windows from <https://git-scm.com/download/win>,
   accepting all the defaults.
2. Open **PowerShell** (Windows key, type `PowerShell`, press Enter).
3. Change into your Documents folder:

        cd $HOME\Documents

4. Clone the repository (use the URL your parent gave you):

        git clone <the-url-your-parent-gave-you>

5. You now have the book's files in a folder under `Documents`.

Either way, when this chapter says "open the book's folder", it means
the one you just placed in Documents.

## 2. Install the Python interpreter

There is more than one way to install Python on Windows. Pick **one** of
the two methods below. If the first fails, try the second.

### Method A: winget (recommended)

Windows 10 and 11 ship with `winget`, a tool that installs software from
the command line. To use it:

1. Press the **Windows key**, type **`PowerShell`**, and open it.
2. Type:

        winget search Python.Python

    A table appears listing packages whose name or description contains
    "Python". Look for a package called **Python 3** published by
    **Python Software Foundation**. Copy the value in the **Id** column
    for that row (it will look something like `Python.Python.3` or
    `Python.Python.3.13`).

3. Install it with:

        winget install --id <paste-the-id-here>

    For example, if the Id is `Python.Python.3.13`, the command is
    `winget install --id Python.Python.3.13`.

4. Close PowerShell and open a new window. This matters: the new window
   picks up the `PATH` change the installer made.
5. Verify the install:

        python --version

    You should see a line that starts with `Python 3.` followed by a
    version number. If you see that, Python is installed. Skip to step 3.

::: warn
If `python --version` prints `'python' is not recognised as the name of a
cmdlet, function, script file, or operable program`, the installer did not
add Python to `PATH`. Use Method B instead.
:::

### Method B: download from python.org

If `winget` did not work, install Python manually:

1. Go to <https://www.python.org/downloads/> and click the yellow
   **Download Python 3** button (it picks the latest version for you).
2. Run the downloaded installer.
3. On the first screen, tick **Add Python to PATH** before clicking
   **Install Now**. This step is easy to miss and important to get right.
4. Click **Install Now** and let it finish.
5. Open a new PowerShell window and run `python --version`. You should
   see the Python version.

## 3. Install a code editor

Use **Visual Studio Code** (*VS Code* for short). It is free, runs on
Windows, and is the same editor most professionals use.

1. Open <https://code.visualstudio.com> and download the installer.
2. Run it. On the **Select Additional Tasks** screen, tick **Add to
   PATH** and **Register Code as an editor for supported file types**.
3. Open VS Code once the install finishes.
4. Install the Python language extension:
    - Click the **Extensions** icon in the left bar (or press
      **Ctrl + Shift + X**).
    - Type **`python`** in the search box.
    - Find the extension called **Python** published by **Microsoft**
      (the publisher's name is shown under the title).
    - Click **Install**.

This adds syntax colouring, autocomplete, and inline error hints for
`.py` files.

## 4. The terminal

VS Code has a built in terminal. Open it with **Ctrl + `** (the backtick
key, usually under `Esc`).

This is where you type `python some-file.py` to run a script; its output
appears in the same terminal.

## 5. Verify everything works

Open VS Code. Choose **File → Open Folder...** and pick the folder where
you cloned this book. The folder tree appears on the left.

In the tree, expand `exercises/07/` and click `01-hello.py`. Its
contents appear in the editor.

Open the terminal (**Ctrl + `**) and type:

    python exercises/07/01-hello.py

You should see this line in the terminal:

    Hello, world!

If you do, the whole setup is working. Move on to Chapter 7.

::: warn
If you see `can't open file 'exercises/07/01-hello.py': [Errno 2] No such
file or directory`, the terminal is pointed at the wrong folder. It should
be open *inside* the book's folder. If not, close the terminal and
re-open the folder with **File → Open Folder...**.
:::

## How the example code is organised

From here on, chapters will tell you to "open `exercises/...`" files, so
it helps to know how that folder is laid out.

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
  homework problem. Try the homework yourself first — the answers are
  there for when you get stuck or want to check your work.

So when Chapter 8 says "Open `exercises/08/homework/01-annotate.py`",
that is the file at exactly that path inside the book folder you opened.

## What this chapter did not cover

- **pygame.** The final part of the book covers pygame for making
  graphical games. For now, everything runs as plain text programs in the
  terminal.
- **Other editors.** Others work fine (Notepad++, Sublime Text, IDLE),
  but the book assumes VS Code from here on. With a different editor the
  keyboard shortcuts change, but the code is identical.
