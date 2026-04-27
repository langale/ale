#!/bin/bash

for d in ale; do
	cd $d
	find . -iname '*.hpp' -o -iname '*.cpp' | xargs /usr/bin/clang-format-19 -i
	cd ..
done
