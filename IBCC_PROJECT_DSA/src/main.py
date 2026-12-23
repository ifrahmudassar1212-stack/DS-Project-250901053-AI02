"""CLI for the IBCC application tracking system. Run: python src/main.py"""
import datetime, itertools, pathlib, sys, time
ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "data_scripts"), str(ROOT / "benchmarks")]
from structures import STRUCTURES, STATUS
from generate_data import generate, load, SERVICES, STATUSES
import benchmark

def show(r):
    print(" | ".join(map(str, r)) if r else "Application not found.")

def ask_id():
    while True:
        v = input("Application ID: ").strip()
        if v.isdigit():
            return int(v)
        print("Digits only.")

def pick(label, options):
    for i, o in enumerate(options, 1):
        print(f"  {i}. {o}")
    while True:
        v = input(label).strip()
        if v.isdigit() and 1 <= int(v) <= len(options):
            return options[int(v) - 1]
        print("Invalid choice.")

def open_store():
    path = ROOT / "data" / "applications.csv"
    if not path.exists():
        generate(100000, path)
    name = pick("Choose data structure: ", list(STRUCTURES))
    store = STRUCTURES[name]()
    for r in load(path):
        store.insert(r)
    print(f"Loaded {len(store)} records into {name}.")
    return store

def main():
    store = open_store()
    while True:
        print("\n1 Register  2 Search  3 Update status  4 Delete  5 Display  6 Counts"
              "\n7 Benchmark  8 Switch structure (reloads CSV)  0 Exit")
        c = input("> ").strip()
        t = time.perf_counter()
        if c == "1":
            key = ask_id()
            if store.search(key):
                print("ID already exists.")
                continue
            name, city = input("Name: ").strip(), input("City: ").strip()
            service = pick("Service: ", SERVICES)
            t = time.perf_counter()
            store.insert([key, name, service, city, str(datetime.date.today()), "Pending"])
            print("Registered.")
        elif c == "2":
            key = ask_id()
            t = time.perf_counter()
            show(store.search(key))
        elif c == "3":
            key, status = ask_id(), pick("New status: ", STATUSES)
            t = time.perf_counter()
            print("Updated." if store.update_status(key, status) else "Not found.")
        elif c == "4":
            key = ask_id()
            if input("Confirm delete (y/n): ").lower() != "y":
                continue
            t = time.perf_counter()
            print("Deleted." if store.delete(key) else "Not found.")
        elif c == "5":
            it = store.items()                      # all records, 20 per page
            while page := list(itertools.islice(it, 20)):
                for r in page:
                    show(r)
                if input("Enter = next page, q = stop: ") == "q":
                    break
            continue
        elif c == "6":
            counts = dict.fromkeys(STATUSES, 0)
            for r in store.items():
                counts[r[STATUS]] += 1
            print(counts, "Total:", len(store))
        elif c == "7":
            benchmark.run()
            continue
        elif c == "8":
            store = open_store()
            continue
        elif c == "0":
            break
        else:
            continue
        print(f"[{(time.perf_counter() - t) * 1000:.3f} ms]")

if __name__ == "__main__":
    main()
