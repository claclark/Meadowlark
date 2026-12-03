#!/usr/bin/env python3

import argparse
import sys

from meadowlark import Meadow


def main():
    parser = argparse.ArgumentParser(description="Search a meadow with BM25")
    parser.add_argument("--meadow", default=".", help="Path to a meadow (default: .)")
    parser.add_argument("query", nargs=argparse.REMAINDER, help="Words to search for")
    args = parser.parse_args()
    query = " ".join(args.query).strip()
    if not query:
        parser.error("supply a query after the meadow path")

    try:
        with Meadow.open(args.meadow) as meadow:
            # The ranker reads the default TF-IDF configuration from the meadow.
            for rank, hit in enumerate(meadow.bm25(query)[:10], start=1):
                end = min(hit.q, hit.p + 63)
                text = " ".join(meadow.translate(hit.p, end).split())
                if end < hit.q:
                    text += " …"
                print(f"{rank}. ({hit.p},{hit.q}) {hit.score:.4f}  {text}")
    except RuntimeError as error:
        sys.exit(str(error))


if __name__ == "__main__":
    main()
