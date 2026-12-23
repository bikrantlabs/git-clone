#!/bin/bash

make -s build && exec ./build/git-clone "$@"