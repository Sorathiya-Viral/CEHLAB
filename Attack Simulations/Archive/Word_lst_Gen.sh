#!/bin/bash
set -euo pipefail

LOGFILE="wordlist_gen_$(date +'%Y%m%d-%H%M%S').log"
exec > >(tee -a "$LOGFILE") 2>&1

# Function to validate charset input against allowed characters using regex
validate_charset() {
  local input="$1"
  local allowed="$2"
  local charset_name="$3"

  if [[ ! $input =~ ^[$allowed]+$ ]]; then
    echo "Invalid characters in $charset_name. Allowed chars: $allowed"
    exit 1
  fi
}

read -rp "Enter Crunch pattern (e.g., ,@@@@^%%%): " pattern
read -rp "Enter expected total password length: " expected_length

pattern_length=${#pattern}
if [[ "$pattern_length" -ne "$expected_length" ]]; then
  echo "Error: Pattern length ($pattern_length) does NOT match expected password length ($expected_length)."
  exit 1
fi

# Allowed character classes regex
lower_allowed='a-z'
upper_allowed='A-Z'
digits_allowed='0-9'
special_allowed='@#$%^&*(),.!?'

read -rp "Enter lowercase charset for '@' positions: " lower
validate_charset "$lower" "$lower_allowed" "lowercase charset"

read -rp "Enter uppercase charset for ',' positions: " upper
validate_charset "$upper" "$upper_allowed" "uppercase charset"

read -rp "Enter digits charset for '%' positions: " digits
validate_charset "$digits" "$digits_allowed" "digits charset"

read -rp "Enter special charset for '^' positions: " specials
validate_charset "$specials" "$special_allowed" "special charset"

# Check pattern vs charset presence
[[ "$pattern" == *"@"* && -z "$lower" ]] && { echo "Error: '@' in pattern but lowercase charset empty."; exit 1; }
[[ "$pattern" == *","* && -z "$upper" ]] && { echo "Error: ',' in pattern but uppercase charset empty."; exit 1; }
[[ "$pattern" == *"%"* && -z "$digits" ]] && { echo "Error: '%' in pattern but digits charset empty."; exit 1; }
[[ "$pattern" == *"^"* && -z "$specials" ]] && { echo "Error: '^' in pattern but specials charset empty."; exit 1; }

len_lower=${#lower}
len_upper=${#upper}
len_digits=${#digits}
len_specials=${#specials}

# Calculate total combinations accurately
total=1
for ((i=0; i<pattern_length; i++)); do
  c=${pattern:i:1}
  case "$c" in
    '@') total=$((total * len_lower)) ;;
    ',') total=$((total * len_upper)) ;;
    '%') total=$((total * len_digits)) ;;
    '^') total=$((total * len_specials)) ;;
  esac
done

size_bytes=$((total * (pattern_length + 1)))
if command -v numfmt >/dev/null 2>&1; then
  size_human=$(numfmt --to=iec-i --suffix=B <<< "$size_bytes")
else
  size_human="${size_bytes} bytes"
fi

echo "Estimated total passwords: $total"
echo "Estimated output file size: $size_human"

read -rp "Proceed with wordlist generation? (y/n): " confirm
if [[ ! "$confirm" =~ ^[Yy]$ ]]; then
  echo "Operation cancelled."
  exit 0
fi

# Crunch expects charset order: lowercase + uppercase + digits + special
charset="${lower}${upper}${digits}${specials}"
echo "Pattern : $charset"
output_file="wordlist_${pattern_length}chars_$(date +'%Y%m%d_%H%M%S').txt"
echo "Generating wordlist at: $output_file"

spinner() {
  local pid=$1
  local delay=0.1
  local spinstr='|/-\'
  while kill -0 "$pid" 2>/dev/null; do
    for ((i=0; i<${#spinstr}; i++)); do
      printf "\rGenerating... %c" "${spinstr:i:1}"
      sleep $delay
    done
  done
  echo -e "\rGeneration complete!   "
}

(crunch "$pattern_length" "$pattern_length" "$charset" -t "$pattern" -o "$output_file") &
pid=$!
spinner "$pid"
wait "$pid"

lines=$(wc -l < "$output_file")
echo "Wordlist generated: $output_file"
echo "Total passwords: $lines"

if command -v notify-send >/dev/null 2>&1; then
  notify-send "Wordlist Generation Complete" "File: $output_file\nPasswords: $lines\nEstimated size: $size_human"
fi

echo "Done."

