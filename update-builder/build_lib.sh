#!/bin/bash
# Rebuilds parts/libjlytheme.so for the cluster's ARM processor
cd "$(dirname "$0")"
../tools/venv/Scripts/python -m ziglang c++ -target aarch64-linux-gnu.2.17 -shared -fPIC -O2 -s -fvisibility=hidden -fno-exceptions -fno-rtti -nostdlib++ -fno-stack-protector -fno-sanitize=all -Wall -Wl,-soname,libjlytheme.so -o parts/libjlytheme.so jlytheme.cpp -ldl
