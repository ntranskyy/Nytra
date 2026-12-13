# contributing

## rules

- you can use ai, but you must understand the code and how it works
- no todo, no stubs

## file header

every source file starts with the license and your name:

    /*
     * license: GPL-2.0-only
     * Copyright (C) 2026, Your Name
     *
     * file.c - what the file does
     */

put your own name and the year you wrote it

## build

    ./build.sh
    qemu-system-i386 -drive format=raw,file=build/nytra.img

test before sending

## pull request

say what changed and why, link the issue if it fixes one, screenshots are welcome

## license

the project is GPL-2.0-only, by sending code you agree to put it under
this license
