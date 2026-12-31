#!/usr/bin/env bash
# Build and test the inventory management system.
# Needs only bash, gcc and standard coreutils.
# Runs in a temporary folder, so data.txt in the repo is not touched.

set -u
REPO="$(cd "$(dirname "$0")" && pwd)"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

FAIL=""
fail() {
    if [ -z "$FAIL" ]; then
        FAIL="$1"
    fi
}
has() {
    if ! grep -Fq -- "$2" "$1"; then
        fail "missing output: $2"
    fi
}
not_has() {
    if grep -Fq -- "$2" "$1"; then
        fail "unexpected output: $2"
    fi
}

COMPILED=1
if ! gcc -Wall -Wextra -std=c11 "$REPO/Inventory_Management_System.c" -o "$TMP/inventory" >"$TMP/cc.txt" 2>&1; then
    COMPILED=0
    fail "compile failed: $(head -n 1 "$TMP/cc.txt")"
elif [ -s "$TMP/cc.txt" ]; then
    COMPILED=0
    fail "compiler warning: $(head -n 1 "$TMP/cc.txt")"
fi

if [ "$COMPILED" = 1 ]; then
    # Phase 1: add, view, update, delete, exit. This also saves data.txt.
    cat >"$TMP/in1.txt" <<'EOF'
1
Apple Juice
2.50
4
1
Best Apples
3.00
5
2
4
2
Green Tea
1.50
10
5
1
7
EOF
    (cd "$TMP" && timeout 5 ./inventory <in1.txt >out1.txt 2>&1)
    rc=$?
    [ "$rc" -eq 0 ] || fail "add/update/delete: expected exit 0, got $rc"
    has "$TMP/out1.txt" "Item added successfully!"
    has "$TMP/out1.txt" "Apple Juice"
    has "$TMP/out1.txt" "Best Apples"
    has "$TMP/out1.txt" "Item updated!"
    has "$TMP/out1.txt" "Item deleted!"
    has "$TMP/out1.txt" "Goodbye!"
    if [ ! -f "$TMP/data.txt" ]; then
        fail "data.txt was not saved"
    else
        has "$TMP/data.txt" "Green Tea 1.50 10"
        not_has "$TMP/data.txt" "Apple Juice"
        not_has "$TMP/data.txt" "Best Apples"
    fi

    # Phase 2: restart and load saved data, view and search the saved item.
    cat >"$TMP/in2.txt" <<'EOF'
2
3
Green Tea
7
EOF
    (cd "$TMP" && timeout 5 ./inventory <in2.txt >out2.txt 2>&1)
    rc=$?
    [ "$rc" -eq 0 ] || fail "restart/load: expected exit 0, got $rc"
    has "$TMP/out2.txt" "======= INVENTORY ======="
    has "$TMP/out2.txt" "Green Tea"
    has "$TMP/out2.txt" "Found: Green Tea | Price: 1.50 | Qty: 10"

    # Phase 3: end of input must save and exit cleanly.
    : >"$TMP/in3.txt"
    (cd "$TMP" && timeout 5 ./inventory <in3.txt >out3.txt 2>&1)
    rc=$?
    [ "$rc" -eq 0 ] || fail "end of input: expected exit 0, got $rc"
    has "$TMP/out3.txt" "Goodbye!"

    # Phase 4: invalid menu input must not loop forever.
    printf 'abc\n7\n' >"$TMP/in4.txt"
    (cd "$TMP" && timeout 5 ./inventory <in4.txt >out4.txt 2>&1)
    rc=$?
    [ "$rc" -eq 0 ] || fail "invalid menu input: expected exit 0, got $rc"
    has "$TMP/out4.txt" "Invalid input!"
    has "$TMP/out4.txt" "Goodbye!"
fi

if [ -z "$FAIL" ]; then
    echo "PASS Inventory_Management_System.c"
    echo
    echo "1 passed, 0 failed"
    exit 0
else
    echo "FAIL Inventory_Management_System.c: $FAIL"
    echo
    echo "0 passed, 1 failed"
    exit 1
fi
