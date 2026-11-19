import csv
from pathlib import Path

src_dir = Path("src")
MATCH_CSV = "dk64_matches.csv"
pragmas = []

for c_file in src_dir.rglob("*.c"):
    if not c_file.is_file():
        continue
    with c_file.open("r", encoding="utf-8", errors="replace") as f:
        for line in f:
            if line.lstrip().startswith("#pragma"):
                ln = line.rstrip("\r\n")
                pragmas.append(ln.split("/")[-1].split(".s")[0])


with open(MATCH_CSV, mode="r", newline="", encoding="utf-8") as file:
    with open("matches.txt", "w") as fh:
        data = list(csv.DictReader(file))
        for entry in data:
            if float(entry["match_percentage"]) > 99.9:
                label = entry["function_name"]
                if label in pragmas:
                    fh.write(f"{label}: https://decomp.me/scratch/{entry['slug']}\n")