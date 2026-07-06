#!/bin/bash
killall nginx &> /dev/null || true
killall php-cgi &> /dev/null || true

mkdir logs
./nginx_build/sbin/nginx -c $(pwd)/nginx_module.conf -p $(pwd) || exit 1
echo "EVENT SERVER_READY"
