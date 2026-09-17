# Tools

## objdiff

[objdiff](https://github.com/encounter/objdiff) is a useful tool for navigating decomps, inspecting object files, and more.

objdiff needs to be downloaded/installed separately.

### objdiff Setup

Generate the matching build target/expected objects:

```sh
make diff-init
```

> **Note**: Make sure to run this on a clean, matching tree. If you already modified files
> run `make clean` and revert all changes and run this again.

then generate the objdiff config:

```sh
python tools/gen_objdiff.py
```

Now in the objdiff GUI select the root of this repo as the project directory and it should be ready to use.

> **Note**: The config will need to be regenerated after adding or removing source files.
