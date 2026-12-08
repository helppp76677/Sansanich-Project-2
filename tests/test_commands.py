from pathlib import Path
from subprocess import run


project = Path(__file__).resolve().parents[1]
commands = []
answers = []
keys = set()

for key in [10, 5, 15, 2, 7, 12, 20, 13, 5, -2147483648, 2147483647]:
    commands.append(f"INSERT {key}")
    keys.add(key)

for removed in [99, 10, 10, 2, 5, 12, 7, 20, 15, 13, -2147483648, 2147483647]:
    commands.append(f"DELETE {removed}")
    keys.discard(removed)
    ordered = sorted(keys)

    for x in [-2147483648, 0, 5, 10, 12, 13, 19, 20, 2147483647]:
        smaller = [v for v in ordered if v < x]
        larger = [v for v in ordered if v > x]
        commands.extend([f"EXISTS {x}", f"PREV {x}", f"NEXT {x}", f"RANK {x}"])
        answers.append("true" if x in keys else "false")
        answers.append(str(smaller[-1]) if smaller else "none")
        answers.append(str(larger[0]) if larger else "none")
        answers.append(str(len(smaller)))

    for k in range(len(ordered) + 2):
        commands.append(f"KTH {k}")
        answers.append(str(ordered[k]) if k < len(ordered) else "none")

    for left, right in [(5, 13), (13, 13), (13, 5), (8, 11), (-2147483648, 2147483647)]:
        commands.append(f"RANGE_COUNT {left} {right}")
        answers.append(str(len([v for v in ordered if left <= v <= right])))

result = run([project / "avlset"], input="\n".join(commands) + "\n",
             text=True, capture_output=True, check=True, timeout=5)
actual = result.stdout.splitlines()
assert len(actual) == len(answers), (len(actual), len(answers))
queries = [cmd for cmd in commands if not cmd.startswith(("INSERT ", "DELETE "))]
for cmd, got, expected in zip(queries, actual, answers):
    assert got == expected, f"{cmd}: ожидалось {expected}, получено {got}"
print("OK")
