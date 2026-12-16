# Snipbox v1: starting point

The files from the Part 2 and Part 3 projects. If you did those
projects, your own repository already has them; use yours.

    spec.md                 the Snipbox v1 spec (Part 3 project)
    CLAUDE.md               project rules for Claude Code (Part 3 project)
    dot-claude/settings.json   copy to .claude/settings.json
    dot-gitignore           copy to .gitignore (Part 2 project)

To start from here:

    mkdir snipbox && cd snipbox
    cp <this folder>/spec.md <this folder>/CLAUDE.md .
    mkdir .claude && cp <this folder>/dot-claude/settings.json .claude/
    cp <this folder>/dot-gitignore .gitignore
    git init && git add . && git commit -m "Add spec and project rules"

Then follow prompts.txt in the parent folder.
