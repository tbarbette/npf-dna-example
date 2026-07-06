#!/bin/bash

# Ensure tools are installed if on Debian/Ubuntu
if command -v apt-get >/dev/null 2>&1; then
    sudo DEBIAN_FRONTEND=noninteractive apt-get update && sudo DEBIAN_FRONTEND=noninteractive apt-get install -yq php-cgi libpcre3-dev zlib1g-dev gcc make wget
fi
mkdir -p c_module php logs

if [ ! -f "nginx_build/sbin/nginx" ]; then
    wget -qO nginx-1.24.0.tar.gz http://nginx.org/download/nginx-1.24.0.tar.gz
    tar -xzf nginx-1.24.0.tar.gz
    cd nginx-1.24.0
    ./configure --prefix=$(pwd)/../nginx_build --add-module=$(pwd)/../c_module
    make -j4 && make install
    cd ..
fi
