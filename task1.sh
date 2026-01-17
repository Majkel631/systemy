#!/bin/bash

FIFO="kolejka_danych"

rm -f "$FIFO"
mkfifo "$FIFO"

(
    sleep 2
    echo "SYSTEM_OK" > "$FIFO"
) &

DANE=$(cat "$FIFO")
DANE_MALE=$(echo "$DANE" | tr 'A-Z' 'a-z')

echo "Odebrano status: $DANE_MALE"

rm "$FIFO"
