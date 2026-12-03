
#!/usr/bin/env bash

# ==========================================
# Push_swap Automated Tester
# ==========================================

set -Eeuo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

PS="${PUSH_SWAP:-$ROOT/push_swap}"
CK="${CHECKER:-$ROOT/checker_linux}"

ITERATIONS=10
SIZES=(3 5 10 20 50 100 500)
TIMEOUT=5
STRATEGY="all"

PASS=0
FAIL=0
SKIP=0

REPORT_DIR="$ROOT/test-reports"
mkdir -p "$REPORT_DIR"

REPORT="$REPORT_DIR/results_$(date +%Y%m%d_%H%M%S).csv"

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

OPS="$TMP/operations"
ERR="$TMP/errors"
RESULT="$TMP/result"

# ==========================================
# Helpers
# ==========================================

normalize_input()
{
    local input="$1"

    input="${input//$'\n'/ }"
    input="${input//$'\t'/ }"

    NORMALIZED="$input"
}

log_result()
{
    local status="$1"
    local category="$2"
    local test_name="$3"
    local input="$4"
    local operations="$5"
    local message="$6"

    printf '%s,%s,%s,%s,%s,%s\n' \
        "$status" "$category" "$test_name" \
        "\"$input\"" "$operations" "\"$message\"" \
        >> "$REPORT"

    if [[ "$status" == "PASS" ]]; then
        ((PASS+=1))
        printf '\033[32m[PASS]\033[0m %s\n' "$test_name"
    elif [[ "$status" == "FAIL" ]]; then
        ((FAIL+=1))
        printf '\033[31m[FAIL]\033[0m %s: %s\n' \
            "$test_name" "$message"
    else
        ((SKIP+=1))
        printf '\033[33m[SKIP]\033[0m %s\n' "$test_name"
    fi
}

run_command()
{
    if command -v timeout >/dev/null 2>&1; then
        timeout "$TIMEOUT" "$@"
    else
        "$@"
    fi
}

# ==========================================
# Valid input test
# ==========================================

test_valid()
{
    local name="$1"
    shift

    local strategy=()
    local numbers=()
    local ops_count=0
    local output=""

    while (($#)); do
        case "$1" in
            --simple|--medium|--complex|--adaptive)
                strategy+=("$1")
                ;;
            *)
                numbers+=("$1")
                ;;
        esac
        shift
    done

    if ! run_command "$PS" "${strategy[@]}" \
        "${numbers[@]}" > "$OPS" 2> "$ERR"; then

        log_result FAIL valid "$name" \
            "${numbers[*]}" 0 "push_swap failed"
        return
    fi

    ops_count="$(wc -l < "$OPS")"
    ops_count="${ops_count//[[:space:]]/}"

    if [[ -x "$CK" ]]; then
        if ! run_command "$CK" "${numbers[@]}" \
            < "$OPS" > "$RESULT" 2> "$ERR"; then

            log_result FAIL valid "$name" \
                "${numbers[*]}" "$ops_count" "checker failed"
            return
        fi

        output="$(<"$RESULT")"

        if [[ "$output" != "OK" ]]; then
            log_result FAIL valid "$name" \
                "${numbers[*]}" "$ops_count" \
                "checker returned: $output"
            return
        fi
    fi

    if [[ ${#numbers[@]} -gt 0 ]]; then
        local sorted=1
        local i

        for ((i = 1; i < ${#numbers[@]}; i++)); do
            if ((numbers[i-1] > numbers[i])); then
                sorted=0
                break
            fi
        done

        if ((sorted == 1 && ops_count != 0)); then
            log_result FAIL valid "$name" \
                "${numbers[*]}" "$ops_count" \
                "already sorted but operations were generated"
            return
        fi
    fi

    log_result PASS valid "$name" \
        "${numbers[*]}" "$ops_count" "OK"
}

# ==========================================
# Invalid input test
# ==========================================

test_invalid()
{
    local name="$1"
    shift

    local output=""

    if run_command "$PS" "$@" > "$OPS" 2> "$ERR"; then
        output="$(cat "$OPS" "$ERR")"

        if [[ "$output" != *"Error"* ]]; then
            log_result FAIL invalid "$name" \
                "$*" 0 "invalid input accepted"
            return
        fi
    fi

    log_result PASS invalid "$name" "$*" 0 "rejected"
}

# ==========================================
# Basic tests
# ==========================================

basic_tests()
{
    echo
    echo "========== BASIC TESTS =========="

    test_valid "one_number" 42
    test_valid "two_sorted" 1 2
    test_valid "two_reverse" 2 1
    test_valid "three_sorted" 1 2 3
    test_valid "three_reverse" 3 2 1
    test_valid "five_numbers" 5 89 1 44 76
    test_valid "negative_numbers" -5 -1 -100 -20
    test_valid "mixed_numbers" 5 -3 0 100 -20

    test_valid "int_min_max" \
        -2147483648 2147483647 0 -1 1

    test_valid "already_sorted" 1 2 3 4 5 6 7 8 9
}

# ==========================================
# Invalid tests
# ==========================================

invalid_tests()
{
    echo
    echo "========== INVALID TESTS =========="

    test_invalid "empty_argument" ""
    test_invalid "duplicate" 1 2 3 2
    test_invalid "duplicate_negative" -1 2 -1
    test_invalid "letters" 1 abc 3
    test_invalid "sign_only_plus" +
    test_invalid "sign_only_minus" -
    test_invalid "double_sign" ++5
    test_invalid "invalid_sign" "+-5"
    test_invalid "int_overflow" 2147483648
    test_invalid "int_underflow" -2147483649
    test_invalid "decimal" 1.5
}

# ==========================================
# Extreme patterns
# ==========================================

extreme_tests()
{
    echo
    echo "========== EXTREME TESTS =========="

    test_valid "extreme_values" \
        -2147483648 2147483647 -1 0 1

    test_valid "negative_order" \
        -100 -90 -80 -70 -60 -50 -40

    test_valid "positive_order" \
        100 90 80 70 60 50 40

    test_valid "alternating" \
        1 100 2 99 3 98 4 97 5 96

    test_valid "extreme_alternating" \
        -2147483648 2147483647 -100 100 0
}

# ==========================================
# Random tests
# ==========================================


random_tests()
{
    local size="$1"
    local iteration="$2"
    local strategy="$3"

    local numbers=()

    # Generate unique numbers between -100000 and 100000
    mapfile -t numbers < <(
        shuf -i 1-200001 -n "$size" |
        awk '{ print $1 - 100001 }'
    )

    if ((${#numbers[@]} != size)); then
        log_result FAIL random "random_${size}_${iteration}" \
            "" 0 "random generation failed"
        return
    fi

    if [[ -n "$strategy" ]]; then
        test_valid "random_${size}_${iteration}_${strategy}" \
            "$strategy" "${numbers[@]}"
    else
        test_valid "random_${size}_${iteration}" \
            "${numbers[@]}"
    fi
}


# ==========================================
# Strategy tests
# ==========================================

strategy_tests()
{
    echo
    echo "========== STRATEGY TESTS =========="

    local strategies=(
        --simple
        --medium
        --complex
        --adaptive
    )

    local strategy

    for strategy in "${strategies[@]}"; do
        test_valid "${strategy}_test" \
            "$strategy" 5 89 1 44 76 20 10 3
    done
}

# ==========================================
# Quoted argument tests
# ==========================================

quoted_tests()
{
    echo
    echo "========== QUOTED INPUT TESTS =========="

    local input
    local numbers=()

    input="  12 34 56  "
    normalize_input "$input"
    read -r -a numbers <<< "$NORMALIZED"
    test_valid "quoted_spaces" "${numbers[@]}"

    numbers=()
    input=$'12\t34\t56'
    normalize_input "$input"
    read -r -a numbers <<< "$NORMALIZED"
    test_valid "quoted_tabs" "${numbers[@]}"

    numbers=()
    input=$'12\n34\n56'
    normalize_input "$input"
    read -r -a numbers <<< "$NORMALIZED"
    test_valid "quoted_newlines" "${numbers[@]}"
}

# ==========================================
# Main
# ==========================================

usage()
{
    echo "Usage:"
    echo "  $0 [--iterations N] [--sizes 3,5,10,100]"
    echo "     [--strategy all|simple|medium|complex|adaptive]"
    echo "     [--timeout N]"
    exit 0
}

while (($#)); do
    case "$1" in
        --iterations)
            ITERATIONS="$2"
            shift 2
            ;;
        --sizes)
            IFS=',' read -r -a SIZES <<< "$2"
            shift 2
            ;;
        --strategy)
            STRATEGY="$2"
            shift 2
            ;;
        --timeout)
            TIMEOUT="$2"
            shift 2
            ;;
        --help|-h)
            usage
            ;;
        *)
            echo "Unknown option: $1"
            usage
            ;;
    esac
done

if [[ ! -x "$PS" ]]; then
    echo "ERROR: push_swap executable not found: $PS"
    exit 1
fi

if [[ ! -x "$CK" ]]; then
    echo "WARNING: checker_linux not found."
    echo "Semantic validation will be skipped."
fi

echo "PASS,TYPE,TEST,INPUT,OPERATIONS,MESSAGE" > "$REPORT"

echo "===================================="
echo "       PUSH_SWAP TEST SUITE"
echo "===================================="
echo "push_swap : $PS"
echo "checker   : $CK"
echo "iterations: $ITERATIONS"
echo "report    : $REPORT"

basic_tests
invalid_tests
extreme_tests
quoted_tests

if [[ "$STRATEGY" == "all" ]]; then
    strategy_tests
fi

if [[ "$STRATEGY" == "simple" ||
      "$STRATEGY" == "medium" ||
      "$STRATEGY" == "complex" ||
      "$STRATEGY" == "adaptive" ]]; then

    strategy_tests
fi

echo
echo "========== RANDOM TESTS =========="

for size in "${SIZES[@]}"; do
    for ((i = 1; i <= ITERATIONS; i++)); do
        if [[ "$STRATEGY" == "all" ]]; then
            random_tests "$size" "$i" ""
        else
            random_tests "$size" "$i" "--$STRATEGY"
        fi
    done
done

# ==========================================
# Summary
# ==========================================

TOTAL=$((PASS + FAIL + SKIP))

echo
echo "===================================="
echo "             SUMMARY"
echo "===================================="
echo "Total : $TOTAL"
echo "PASS  : $PASS"
echo "FAIL  : $FAIL"
echo "SKIP  : $SKIP"
echo "===================================="
echo "CSV report: $REPORT"

if ((FAIL > 0)); then
    exit 1
fi

exit 0

