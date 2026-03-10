# Courier
A small and lightweight actor model in C

## Build system
Courier uses [nob.h](https://github.com/tsoding/nob.h) as its sole build system (via git submodule).

## Build
```bash
git submodule update --init --recursive
cc -o nob nob.c
./nob
```

## Run unit tests
```bash
./nob test
```
