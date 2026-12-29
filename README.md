# brainfuck

A Brainfuck interpreter in C, written to get properly comfortable with C, pointers and `malloc`. A Haskell version is planned.

![The Mandelbrot set drawn in letters in a terminal](docs/mandelbrot.png)

*Erik Bosman's Mandelbrot program running in this interpreter.*

## Build and run

You need `clang` and `make`.

```sh
make
./bf programs/hello.bf
```

`make` builds with AddressSanitizer and UndefinedBehaviorSanitizer switched on, which is good for catching bugs but slow. For a fast build:

```sh
make bf_fast
```

Programs read from standard input:

```sh
printf 'hello' | ./bf programs/cat.bf
```

## How it behaves

Brainfuck leaves a few things up to the interpreter. This one does the following:

| Situation | Behaviour |
| --- | --- |
| Cell goes past 255 or below 0 | Wraps around |
| Pointer leaves the 30,000-cell tape | Stops with an error |
| `,` when the input has run out | Sets the cell to 0 |
| Unmatched `[` or `]` | Reports it before running anything |

Error positions count commands from 0, ignoring comments.

## How it works

1. **Read** the file and keep only the eight command characters.
2. **Match** the brackets using a stack, and store each one's partner in a jump table.
3. **Run** the commands, using the table to jump straight to the other end of a loop.

## In the browser

The interpreter runs one command at a time, so it can also be compiled to WebAssembly and stepped through from JavaScript. You need [Emscripten](https://emscripten.org/).

```sh
mkdir -p web
make web/bf.js
python3 -m http.server -d web
```

Then open `http://localhost:8000/test.html`.

| File | What it does |
| --- | --- |
| `machine.c` | The interpreter |
| `main.c` | The command line version |
| `web.c` | The browser version |

## Tests

`tests/` has valid and broken bracket programs. `programs/` has small programs that check loops, input, wrapping and both ends of the tape.

```sh
for f in tests/*.bf; do echo "== $f"; ./bf "$f"; done
```

## Speed

Timed on an M4 Max MacBook:

| Program | Build | Time |
| --- | --- | --- |
| Mandelbrot | `bf_fast` | 19.0s |
| Mandelbrot | `bf` (sanitizers on) | 151.8s |
| Hello World, inside `dbfi`, inside `dbfi` | `bf_fast` | 27.4s |

`dbfi` is a Brainfuck interpreter written in Brainfuck, so that last one is an interpreter running an interpreter running an interpreter. To try it, save `dbfi.b` as `programs/dbfi.bf`, then:

```sh
(cat programs/dbfi.bf; printf '!'; cat programs/hello.bf; printf '!') | ./bf_fast programs/dbfi.bf
```

## Credits

These programs aren't mine. The first two aren't included in this repo:

- [`dbfi`](https://brainfuck.org/) by Daniel B. Cristofani
- [`mandelbrot`](https://docs.rs/crate/blazefuck/latest/source/examples/mandelbrot.b) by Erik Bosman
- `programs/hello.bf` is a widely shared Hello World example

## Licence

My code is under the [MIT licence](LICENSE).
