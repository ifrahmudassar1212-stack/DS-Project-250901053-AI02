"""Random operations checked against a dict reference. Run: python tests/test_structures.py"""
import pathlib, random, sys
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent / "src"))
from structures import STRUCTURES

def balanced(n):
    if n is None:
        return 0
    l, r = balanced(n.left), balanced(n.right)
    assert abs(l - r) <= 1
    return 1 + max(l, r)

for name, cls in STRUCTURES.items():
    s, ref, rng = cls(), {}, random.Random(1)
    assert s.search(1) is None and not s.delete(1)
    for step in range(30000):
        k, op = rng.randrange(800), rng.randrange(4)
        if op == 0 and k not in ref:
            ref[k] = [k, "n", "s", "c", "d", "Pending"]
            assert s.insert(ref[k])
        elif op == 1:
            assert s.delete(k) == (ref.pop(k, None) is not None)
        elif op == 2:
            assert s.update_status(k, "Approved") == (k in ref)
        else:
            assert s.search(k) == ref.get(k)
    assert len(s) == len(ref) and sorted(r[0] for r in s.items()) == sorted(ref)
    if name == "AVL":
        balanced(s.root)
    print(name, "OK")
