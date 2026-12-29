#!/usr/bin/sh

cd include/deps

git clone --branch 3.4 --depth 1 https://github.com/glfw/glfw glfw-3.4

git clone --branch v0.9.7 --depth 1 https://github.com/recp/cglm cglm

cd ../..
