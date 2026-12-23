"""Generate synthetic (fictional) IBCC-style applications. Usage: python data_scripts/generate_data.py [N]"""
import csv, datetime, pathlib, random, sys

HEADER = ["app_id", "name", "service", "city", "date", "status"]
FIRST = "Ali Ahmed Hamza Usman Bilal Ayesha Fatima Zainab Maryam Hira Saad Iqra Danish Noor".split()
LAST = "Khan Ahmed Malik Shah Afridi Qureshi Butt Raza Yousafzai Siddiqui".split()
SERVICES = ["SSC Attestation", "HSSC Attestation", "O-Level Equivalence", "A-Level Equivalence"]
CITIES = ["Islamabad", "Lahore", "Karachi", "Peshawar", "Quetta", "Multan", "Abbottabad"]
STATUSES = ["Pending", "Approved", "Rejected"]

def generate(n=100000, path="data/applications.csv", seed=42):
    rng = random.Random(seed)
    ids = rng.sample(range(10_000_000, 100_000_000), n)
    start = datetime.date(2025, 1, 1)
    pathlib.Path(path).parent.mkdir(exist_ok=True)
    with open(path, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(HEADER)
        for i in ids:
            w.writerow([i, f"{rng.choice(FIRST)} {rng.choice(LAST)}", rng.choice(SERVICES),
                        rng.choice(CITIES), start + datetime.timedelta(rng.randrange(700)),
                        rng.choices(STATUSES, [5, 4, 1])[0]])

def load(path="data/applications.csv"):
    with open(path, newline="") as f:
        r = csv.reader(f)
        next(r)
        return [[int(row[0]), *row[1:]] for row in r]

if __name__ == "__main__":
    generate(int(sys.argv[1]) if len(sys.argv) > 1 else 100000)
    print("Saved data/applications.csv")
