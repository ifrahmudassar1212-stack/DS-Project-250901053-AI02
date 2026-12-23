"""Three from-scratch structures with one interface:
insert(rec), search(id), update_status(id, status), delete(id), items().
A record is a list: [app_id, name, service, city, date, status]."""
ID, NAME, SERVICE, CITY, DATE, STATUS = range(6)


class DynamicArray:
    """Unsorted array with manual doubling. Precondition for insert: ID is new."""
    def __init__(self):
        self._cap, self._n = 8, 0
        self._a = [None] * 8

    def __len__(self):
        return self._n

    def _resize(self, cap):
        new = [None] * cap
        for i in range(self._n):
            new[i] = self._a[i]
        self._a, self._cap = new, cap

    def insert(self, rec):
        if self._n == self._cap:
            self._resize(self._cap * 2)
        self._a[self._n] = rec
        self._n += 1
        return True

    def _index(self, key):
        a = self._a
        for i in range(self._n):
            if a[i][ID] == key:
                return i
        return -1

    def search(self, key):
        i = self._index(key)
        return None if i < 0 else self._a[i]

    def update_status(self, key, status):
        rec = self.search(key)
        if rec is None:
            return False
        rec[STATUS] = status
        return True

    def delete(self, key):
        i = self._index(key)
        if i < 0:
            return False
        self._n -= 1
        self._a[i] = self._a[self._n]      # order is irrelevant: move last into gap
        self._a[self._n] = None
        if self._cap > 8 and self._n < self._cap // 4:
            self._resize(self._cap // 2)
        return True

    def items(self):
        for i in range(self._n):
            yield self._a[i]


class _Node:
    __slots__ = ("key", "rec", "left", "right", "height")

    def __init__(self, rec):
        self.key, self.rec = rec[ID], rec
        self.left = self.right = None
        self.height = 1


def _h(n):
    return n.height if n else 0


def _fix(n):
    n.height = 1 + max(_h(n.left), _h(n.right))


def _rot_right(y):
    x = y.left
    y.left, x.right = x.right, y
    _fix(y)
    _fix(x)
    return x


def _rot_left(x):
    y = x.right
    x.right, y.left = y.left, x
    _fix(x)
    _fix(y)
    return y


def _balance(n):
    _fix(n)
    bf = _h(n.left) - _h(n.right)
    if bf > 1:
        if _h(n.left.left) < _h(n.left.right):      # Left-Right case
            n.left = _rot_left(n.left)
        return _rot_right(n)                        # Left-Left case
    if bf < -1:
        if _h(n.right.right) < _h(n.right.left):    # Right-Left case
            n.right = _rot_right(n.right)
        return _rot_left(n)                         # Right-Right case
    return n


class AVLTree:
    def __init__(self):
        self.root, self._n = None, 0

    def __len__(self):
        return self._n

    def height(self):
        return _h(self.root)

    def insert(self, rec):
        before = self._n
        self.root = self._insert(self.root, rec)
        return self._n > before

    def _insert(self, node, rec):
        if node is None:
            self._n += 1
            return _Node(rec)
        if rec[ID] < node.key:
            node.left = self._insert(node.left, rec)
        elif rec[ID] > node.key:
            node.right = self._insert(node.right, rec)
        else:
            return node                              # duplicate rejected
        return _balance(node)

    def search(self, key):
        n = self.root
        while n:
            if key == n.key:
                return n.rec
            n = n.left if key < n.key else n.right
        return None

    def update_status(self, key, status):
        rec = self.search(key)
        if rec is None:
            return False
        rec[STATUS] = status
        return True

    def delete(self, key):
        before = self._n
        self.root = self._delete(self.root, key)
        return self._n < before

    def _delete(self, node, key):
        if node is None:
            return None
        if key < node.key:
            node.left = self._delete(node.left, key)
        elif key > node.key:
            node.right = self._delete(node.right, key)
        else:
            if node.left is None or node.right is None:
                self._n -= 1
                return node.left or node.right
            succ = node.right                        # in-order successor
            while succ.left:
                succ = succ.left
            node.key, node.rec = succ.key, succ.rec
            node.right = self._delete(node.right, succ.key)
        return _balance(node)

    def items(self):                                 # in-order = sorted by ID
        stack, n = [], self.root
        while stack or n:
            while n:
                stack.append(n)
                n = n.left
            n = stack.pop()
            yield n.rec
            n = n.right


_DELETED = object()                                  # tombstone


class HashTable:
    """Open addressing, linear probing, tombstones, max load 0.6."""
    MAX_LOAD = 0.6

    def __init__(self, bits=4):
        self._init(bits)

    def _init(self, bits):
        self.bits, self.cap = bits, 1 << bits
        self.slots = [None] * self.cap
        self._n = self._used = 0                     # used = live + tombstones

    def __len__(self):
        return self._n

    def _home(self, key):                            # Fibonacci (multiplicative) hashing
        return ((key * 11400714819323198485) & 0xFFFFFFFFFFFFFFFF) >> (64 - self.bits)

    def _find(self, key):
        i, mask, slots = self._home(key), self.cap - 1, self.slots
        while slots[i] is not None:
            if slots[i] is not _DELETED and slots[i][ID] == key:
                return i
            i = (i + 1) & mask
        return -1

    def _rehash(self):
        old = self.slots
        bits = self.bits + 1 if self._n >= self.cap * 0.3 else self.bits
        self._init(bits)
        for r in old:
            if r is not None and r is not _DELETED:
                self.insert(r)

    def insert(self, rec):
        if self._used + 1 > self.cap * self.MAX_LOAD:
            self._rehash()
        i, mask, slots, grave = self._home(rec[ID]), self.cap - 1, self.slots, -1
        while slots[i] is not None:
            if slots[i] is _DELETED:
                if grave < 0:
                    grave = i
            elif slots[i][ID] == rec[ID]:
                return False
            i = (i + 1) & mask
        if grave >= 0:
            i = grave                                # reuse tombstone
        else:
            self._used += 1
        slots[i] = rec
        self._n += 1
        return True

    def search(self, key):
        i = self._find(key)
        return None if i < 0 else self.slots[i]

    def update_status(self, key, status):
        rec = self.search(key)
        if rec is None:
            return False
        rec[STATUS] = status
        return True

    def delete(self, key):
        i = self._find(key)
        if i < 0:
            return False
        self.slots[i] = _DELETED
        self._n -= 1
        return True

    def items(self):
        for r in self.slots:
            if r is not None and r is not _DELETED:
                yield r


STRUCTURES = {"Array": DynamicArray, "AVL": AVLTree, "Hash": HashTable}
