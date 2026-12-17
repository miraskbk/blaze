# blaze

A compiler for my own language in c++. Compiles `.bz` files to ARM64 asm for macOS.

## Example
`test.bz`:

```
return 10;
```

```
$ ./blaze test.bz
Executing...
Exit code: 10
```


## Build
```
mkdir build && cd build
cmake ..
cmake --build .
./blaze ../test.bz
```

## Status
- [x] Tokenizer
- [x] codegen for `return <integer>;`
- [x] parser
- [x] arithmetic operations(addition and subtraction / no operator precedence)
- variables
- if/else
- functions