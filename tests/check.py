"""Check contest executables using independent small-instance oracles."""
import argparse
from itertools import product
from pathlib import Path
import random
import subprocess


def check(directory, task, data, verify):
    try:
        result = subprocess.run([directory.resolve() / task], input=data, text=True,
                                capture_output=True, timeout=25 if task == "G" else 20)
        if result.returncode:
            raise ValueError(f"exit {result.returncode}: {result.stderr}")
        if not verify(result.stdout):
            raise ValueError(f"unexpected output: {result.stdout!r}")
    except (ValueError, subprocess.TimeoutExpired) as error:
        raise SystemExit(f"{task} failed: {error}\nInput:\n{data}") from error


def rows(header, items):
    return "".join(" ".join(map(str, row)) + "\n" for row in [header, *items])


def check_g(directory, capacity, items, expected=None):
    if expected is None:
        choices = product(*(range(count + 1) for _, _, count in items))
        expected = max(sum(k * value for k, (_, value, _) in zip(choice, items))
                       for choice in choices
                       if sum(k * weight for k, (weight, _, _) in zip(choice, items)) <= capacity)
    data = rows((len(items), capacity), items)
    check(directory, "G", data, lambda output: output.split() == [str(expected)])


def check_h(directory, lower, upper, items, expected):
    def valid(output):
        lines = output.strip().splitlines()
        if not lines or len(lines[0].split()) != 1:
            return False
        count = int(lines[0])
        if count == 0:
            return len(lines) == 1 and expected in (None, 0)
        if len(lines) != 2 or expected is None:
            return False
        indices = list(map(int, lines[1].split()))
        if len(indices) != count or len(set(indices)) != count:
            return False
        if any(i < 1 or i > len(items) for i in indices):
            return False
        weight = sum(items[i - 1][0] for i in indices)
        value = sum(items[i - 1][1] for i in indices)
        return lower <= weight <= upper and value == expected

    check(directory, "H", rows((len(items), lower, upper), items), valid)


def small_tests(directory, cases, seed):
    rng = random.Random(seed)
    check_g(directory, 100, [(2, 1, 100), (7, 100, 3)], 339)
    check_h(directory, 6, 8, [(3, 10), (7, 3), (8, 2)], 3)
    check_h(directory, 0, 0, [(1, 1)], 0)
    check_h(directory, 1, 2, [(3, 1)], None)
    for _ in range(cases):
        groups = [(rng.randint(1, 15), rng.choice([10**9, rng.randint(1, 20)]),
                   rng.randint(1, 4)) for _ in range(rng.randint(1, 5))]
        check_g(directory, rng.randint(1, 35), groups)
        diamonds = [(rng.randint(1, 15), rng.choice([10**15, rng.randint(1, 8)]))
                    for _ in range(rng.randint(1, 11))]
        lower = rng.randint(0, 65)
        upper = lower + rng.randint(0, 15)
        totals = [(0, 0)]
        for weight, value in diamonds:
            totals += [(w + weight, v + value) for w, v in totals]
        best = max((v for w, v in totals if lower <= w <= upper), default=None)
        check_h(directory, lower, upper, diamonds, best)
    print(f"Passed samples, edge cases and {cases} random cases per task (seed {seed}).")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("directory", type=Path)
    parser.add_argument("--cases", type=int, default=400)
    parser.add_argument("--seed", type=int, default=26)
    parser.add_argument("--stress", action="store_true")
    args = parser.parse_args()
    if args.stress:
        check_g(args.directory, 100000, [(1, 10**9, 10**9)] * 300, 10**14)
        check_h(args.directory, 32 * 10**15, 10**18, [(10**15, 10**15)] * 32, 32 * 10**15)
        print("Passed both maximum-size cases.")
    else:
        small_tests(args.directory, args.cases, args.seed)


if __name__ == "__main__":
    main()
