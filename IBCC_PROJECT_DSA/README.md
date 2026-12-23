# IBCC Attestation & Equivalence Application Tracking System
Manages synthetic student applications and compares an unsorted dynamic array, an AVL tree and an open-addressing hash table, all written from scratch in Python (3.8+).

## Run
    python data_scripts/generate_data.py     # 100,000 records
    python src/main.py                       # interactive CLI
    python tests/test_structures.py          # correctness tests
    python benchmarks/benchmark.py           # writes CSV logs
    pip install -r requirements.txt
    python report/make_report.py "Name" RegNo Section https://github.com/USER/REPO "CPU, RAM, OS"

## Summary at N = 100,000
| Structure | 1k searches (ms) | 10k mixed (ms) | Peak MB |
|---|---|---|---|
| Array | 1608.494 | 12729.534 | 1.501 |
| AVL | 1.324 | 33.593 | 6.867 |
| Hash | 0.67 | 9.458 | 3.001 |

Times depend on the machine; see benchmarks/results.csv.
