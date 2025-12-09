: <<'COMMENT'
Write a Menu driven shell script to perform addition, subtraction, Multiplication and
Division operators.
COMMENT

#!/bin/bash

while true; do
    read -p "Enter First Number: " num1
    read -p "Enter Operator (+, -, *, /): " op
    read -p "Enter Second Number: " num2

    case "$op" in
        +)
            result=$((num1 + num2))
            ;;
        -)
            result=$((num1 - num2))
            ;;
        \*)
            result=$((num1 * num2))
            ;;
        /)
            if [ "$num2" -eq 0 ]; then
                echo "Error: Division by zero is not allowed."
                continue
            fi
            result=$(echo "scale=2; $num1 / $num2" | bc)
            ;;
        *)
            echo "Invalid operator. Please use +, -, *, or /."
            continue
            ;;
    esac

    echo "$num1 $op $num2 = $result"

    read -p "Do you want to perform another calculation? (Y/N): " choice
    if [[ "$choice" != "y" && "$choice" != "Y" ]]; then
        echo "Exiting..."
        break
    fi
done

: <<'OUTPUT'
Enter First Number: 15
Enter Operator (+, -, *, /): +
Enter Second Number: 10
15 + 10 = 25
Do you want to perform another calculation? (Y/N): Y
Enter First Number: 10
Enter Operator (+, -, *, /): -
Enter Second Number: 5
10 - 5 = 5
Do you want to perform another calculation? (Y/N): Y
Enter First Number: 12
Enter Operator (+, -, *, /): *
Enter Second Number: 3
12 * 3 = 36
Do you want to perform another calculation? (Y/N): Y
Enter First Number: 75
Enter Operator (+, -, *, /): /
Enter Second Number: 5
75 / 5 = 15.00
Do you want to perform another calculation? (Y/N): N
Exiting...
OUTPUT