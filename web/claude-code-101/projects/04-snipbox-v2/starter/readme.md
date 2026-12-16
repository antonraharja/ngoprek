# Snipbox v2: starting point

Part 5 starts from Snipbox v1: your own repository from the Part 4
project, or a copy of `projects/03-snipbox-v1/finished/`.

To start from the copy, from the folder that holds `projects/`:

    cp -r projects/03-snipbox-v1/finished snipbox
    cp projects/03-snipbox-v1/starter/dot-gitignore snipbox/.gitignore
    cd snipbox
    git init
    git add -A
    git commit -m "Snipbox v1"

The `.gitignore` keeps the database file and the binary out of the
repository. Then follow `prompts.txt` in `projects/04-snipbox-v2/`. The
reference result is `projects/04-snipbox-v2/finished/`.
