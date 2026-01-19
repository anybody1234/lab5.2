#!/bin/bash

set -u

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
TEST_DIR="$SCRIPT_DIR/../tests"
PARSER="$SCRIPT_DIR/kplc"
BINCOMPARE="$SCRIPT_DIR/bincompare"

# Kiểm tra xem file parser có tồn tại không
if [ ! -f "$PARSER" ]; then
    echo "Không thấy kplc -> đang chạy make trong $SCRIPT_DIR"
    (cd "$SCRIPT_DIR" && make) || exit 1
fi

if [ ! -f "$BINCOMPARE" ]; then
    echo "Không thấy bincompare -> đang build bincompare"
    gcc -Wall -O2 -o "$BINCOMPARE" "$SCRIPT_DIR/bincompare.c" || exit 1
fi

echo "========================================"
echo "      BẮT ĐẦU CHẠY TOÀN BỘ TEST"
echo "========================================"

PASS_COUNT=0
FAIL_COUNT=0

# Chạy các test example1..example4
for i in 1 2 3 4
do
    INPUT_FILE="$TEST_DIR/example$i.kpl"
    EXPECTED_FILE="$TEST_DIR/example$i"
    OUTPUT_FILE="$SCRIPT_DIR/output_example$i"

    # Kiểm tra file input có tồn tại không
    if [ ! -f "$INPUT_FILE" ]; then
        echo "Test $i: Bỏ qua (Không tìm thấy $INPUT_FILE)"
        continue
    fi

        # Compile kpl -> binary
        "$PARSER" "$INPUT_FILE" "$OUTPUT_FILE" >/dev/null 2>&1

        if [ $? -ne 0 ]; then
            echo -e "Test example$i.kpl: \033[0;31m[FAILED]\033[0m (kplc error)"
            ((FAIL_COUNT++))
            continue
        fi

        "$BINCOMPARE" "$OUTPUT_FILE" "$EXPECTED_FILE" >/dev/null 2>&1
        if [ $? -eq 0 ]; then
            echo -e "Test example$i.kpl: \033[0;32m[PASSED]\033[0m"
            ((PASS_COUNT++))
        else
            echo -e "Test example$i.kpl: \033[0;31m[FAILED]\033[0m (binary differs)"
            ((FAIL_COUNT++))
        fi

        rm -f "$OUTPUT_FILE"
done

rm -f "$SCRIPT_DIR/output_example"* 2>/dev/null || true

echo "========================================"
echo "TỔNG KẾT:"
echo -e "PASSED: \033[0;32m$PASS_COUNT\033[0m"
echo -e "FAILED: \033[0;31m$FAIL_COUNT\033[0m"
echo "========================================"