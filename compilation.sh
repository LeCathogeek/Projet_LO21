#!/usr/bin/bash

cmake sources && make && rm -r CMakeFiles && rm CMakeCache.txt && rm Makefile && rm cmake_install.cmake
