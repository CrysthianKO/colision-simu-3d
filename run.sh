#!/bin/bash

BUILD_DIR="build"
PROJECT_NAME="ParticleCollisionOpenGL"

NUMBER_PARTICLES=$1
BOX_SIZE=$2

if [-z "$1"] || [-z "$2"]; then
    echo "Erro! Uso correto: ./run.sh <numero_de_esferas> <tamanho_caixa>"
    exit 1 
fi

if [ ! -d "$BUILD_DIR" ]; then
    echo "Build directory not found. Configuring project..."
    mkdir "$BUILD_DIR"
    cmake -B "$BUILD_DIR" -S .
fi

echo "Building project (will only recompile changed files)..."
cmake --build "$BUILD_DIR"


$BUILD_DIR/$PROJECT_NAME $NUMBER_PARTICLES $BOX_SIZE