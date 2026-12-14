#!/bin/sh
set -e

spawn-fcgi -p 8080 -f /usr/local/bin/server
exec nginx -g "daemon off;"