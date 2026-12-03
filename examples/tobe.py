#!/usr/bin/env python3

import argparse
import meadowlark as lark

def sanitize(s: str) -> str:
    return s.replace("\n", " ")

def main():
    parser = argparse.ArgumentParser(description='Find "to be or not to be" in a meadow')
    parser.add_argument("--meadow", "--burrow", default=".", help="Path to a meadow (default: .)")
    args = parser.parse_args()

    try:
        meadow = lark.Meadow.open(args.meadow)
        with meadow:
            for p, q, _ in meadow.hopper("\"to be or not to be\""):
                print(p, q, sanitize(meadow.translate(p,q)))
    except RuntimeError as e:
        print(e)

if __name__ == "__main__":
    main()
