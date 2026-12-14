ESH
===

ESH is a lightweight Unix shell written in C, originally forked from Stephen Brennan's [`brenns10/lsh`](https://github.com/brenns10/lsh). While `lsh` demonstrates the core `read → parse → fork → exec → wait` lifecycle, ESH expands on that minimal foundation to become a more capable, feature-rich shell for everyday use.

### Roadmap
* [ ] **Persistent history:** Save and recall command history via `~/.esh_history`.
* [ ] **More to come:** ...

## Building & Running

Compile with:
```bash
gcc -Wall -Wextra -Iinclude src/*.c -o esh
```

Or compile using the standard-library `getline()` implementation:
```bash
gcc -Wall -Wextra -DESH_USE_STD_GETLINE -Iinclude src/*.c -o esh
```

Run the shell:
```bash
./esh
```


## Contributing

Contributions, bug reports, and feature ideas are welcome! Feel free to open an issue or submit a pull request if you find a bug or want to help implement items from the roadmap.

License
-------

This code is in the public domain (see [UNLICENSE](UNLICENSE) for more details).
This means you can use, modify, and distribute it without any restriction.  I
appreciate, but don't require, acknowledgement in derivative works.

[1]: http://brennan.io/2015/01/16/write-a-shell-in-c/
