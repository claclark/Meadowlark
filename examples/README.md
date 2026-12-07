# Query a meadow from Python

Run the examples from the root of this repository after
[building the Python package](../README.md#build-from-source-on-linux).
If you already have a meadow, set `meadow` to its path and skip to the queries.

## Create a sample meadow

This creates three TSV rows in a temporary directory. The native tools come
from the sibling [Cottontail checkout](https://github.com/claclark/Cottontail).

```sh
demo=$(mktemp -d)
meadow="$demo/demo.meadow"
apps=../Cottontail/bazel-bin/apps
printf '1\tTo be or not to be\n2\tA lunar eclipse darkens the Moon\n3\tA robin follows the gardener\n' > "$demo/notes.tsv"
"$apps/meadowlark" --meadow "$meadow" --create --tsv "$demo/notes.tsv"
"$apps/forage" --meadow "$meadow" --container=: --id=:0: --stemmer=porter :1: tf-idf
```

The first command-line tool indexes each row as a data object (`:`). The
second adds the default TF-IDF annotations to the text in column 1 (`:1:`).
Only the BM25 example needs this step.

## Try the queries

```sh
python examples/browse.py --meadow "$meadow"
```

At the `>>` prompt, enter `/` to see the indexed filename, `@` to see how the
TSV and its ranking annotations are described, or `:1:` to see the three text
fields. Press Ctrl-D to exit.

```sh
python examples/tobe.py --meadow "$meadow"
python examples/bm25.py --meadow "$meadow" lunar eclipse
```

The phrase example prints the matching passage from the first row. The BM25
example takes the remaining words as one query and prints up to ten scored
excerpts. In this sample, the eclipse row is the hit. For a larger worked
example, see [Cottontail’s MS MARCO demo](https://github.com/claclark/Cottontail/blob/main/msm-demo.md).

For shortest-substring ranking, pass a GCL query. In this sample the default
container (`:`) ranks whole rows. Use `--container :1:` to rank the text
fields instead. Each result prints the cover’s token addresses and up to 64
tokens of surrounding text from the same container. Covers longer than 64
tokens show their first 64.

```sh
python examples/ssr.py --meadow "$meadow" eclipse
python examples/ssr.py --meadow "$meadow" --container :1: --depth 3 '"lunar eclipse"'
```
