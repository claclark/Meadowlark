#!/usr/bin/env python3

import argparse
import sys

from meadowlark import Meadow


def main():
    parser = argparse.ArgumentParser(description="Rank GCL matches by shortest substring")
    parser.add_argument("--meadow", default=".", help="Path to a meadow (default: .)")
    parser.add_argument("--container", help="GCL query selecting containers (default: :)")
    parser.add_argument("--depth", type=int, default=10, help="Maximum hits (default: 10)")
    parser.add_argument("query", help="GCL query, quoted if it contains spaces")
    args = parser.parse_args()
    if args.depth < 0:
        parser.error("--depth must be nonnegative")

    try:
        with Meadow.open(args.meadow) as meadow:
            hits = meadow.ssr(args.query, depth=args.depth, container=args.container)
            for rank, hit in enumerate(hits, start=1):
                width = min(64, hit.container_q - hit.container_p + 1)
                cover_length = hit.q - hit.p + 1
                start = hit.p - max(0, width - cover_length) // 2
                start = max(hit.container_p, min(start, hit.container_q - width + 1))
                end = start + width - 1
                text = " ".join(meadow.translate(start, end).split())
                if start > hit.container_p:
                    text = "… " + text
                if end < hit.container_q:
                    text += " …"
                print(f"{rank}. ({hit.p},{hit.q}) {hit.score:.4f}  {text}")
    except RuntimeError as error:
        sys.exit(str(error))


if __name__ == "__main__":
    main()
