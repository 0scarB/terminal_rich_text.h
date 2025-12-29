#!/bin/sh

if [ -f ./terminal_rich_text ]; then
    rm ./terminal_rich_text
fi

cc -O3 -o ./terminal_rich_text ./terminal_rich_text.c
./terminal_rich_text

rm ./terminal_rich_text

