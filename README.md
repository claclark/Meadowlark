# Meadowlark

Meadowlark gives Python programs a way to search a directory of indexed files
and discover what those files contain. This repository provides the Python
package. The indexing engine, the native Meadow implementation, and the
command-line tools that create and enrich meadows live in
[Cottontail](https://github.com/claclark/Cottontail).

## Explore an existing meadow

If you arrive in a directory containing `.meadow/`, open the current directory.
The same Python code works when the meadow is served by a local Meadowlark
server. To open a meadow elsewhere, pass its path to `Meadow.open(path)`.

```python
from meadowlark import Meadow

with Meadow.open() as meadow:
    for p, q, _ in meadow.hopper("/"):
        print(meadow.translate(p, q))
```

`/` lists indexed filenames. A *hopper* iterates the matches of a query,
returning the inclusive start and end token addresses and an annotation value.
`translate(p, q)` retrieves the text at those addresses. The `with` block keeps
both operations in the same snapshot.

Try `@` next to read the metadata. For example, a TSV metadata record tells
you which features identify its columns. A `tf-idf` forager record tells you
which content was annotated for ranking. The [examples](examples/README.md)
show how to explore those records interactively, look up a phrase, and run BM25.
They also show how to create a small meadow from scratch.

## Build from source on Linux

The Python extension links to the Bazel build in a sibling Cottontail checkout.
Start in the root of this Python repository. If you already have both checkouts
side by side, skip the clone. Use a Cottontail revision that includes
`meadowlark/meadow.h`. Cottontail's installation instructions cover the compiler,
zlib headers, and installing Bazel via Bazelisk.
[Cottontail installation](https://github.com/claclark/Cottontail#installation)

```sh
git clone https://github.com/claclark/Cottontail.git ../Cottontail
```

Use a Python environment with development headers. The local build has been
exercised with CPython 3.9. To create an environment with Conda:

```sh
conda create -n meadow python=3.9 pip
conda activate meadow
```

Build the native library and tools, then install the Python package into the
active environment in editable mode:

```sh
make cottontail
make deps
make
make checking
```

`make checking` imports the extension and shows which shared libraries it
loads. Keep the sibling checkout in place while using this development build.
