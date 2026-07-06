#!/bin/bash
killall nginx &> /dev/null || true
killall php-cgi &> /dev/null || true

echo "Launching php-cgi"
export PHP_FCGI_CHILDREN=16
export PHP_FCGI_MAX_REQUESTS=10000
nohup php-cgi -b 127.0.0.1:9000 &

mkdir logs
./nginx_build/sbin/nginx -c $(pwd)/nginx_php.conf -p $(pwd) || exit 1
echo "EVENT SERVER_READY"
