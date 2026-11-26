#!/usr/bin/bash

rm PROJET_LO21 ; cmake sources && make && rm -r CMakeFiles && rm CMakeCache.txt && rm Makefile && rm cmake_install.cmake && rm libLO21_Library.a && echo "Le projet a bien été compilé !"
