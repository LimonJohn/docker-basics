FROM debian:13

COPY server/server.c /tmp/server.c

RUN apt-get update && \
    DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
        nginx spawn-fcgi libfcgi-dev gcc libc6-dev libcap2-bin curl && \
    gcc -o /usr/local/bin/server /tmp/server.c -lfcgi && \
    mkdir -p /var/cache/nginx && chown -R www-data:www-data /var/log/nginx /var/cache/nginx /var/lib/nginx && \
    setcap cap_net_bind_service=+ep /usr/sbin/nginx && \
    rm -rf /var/lib/apt/lists/* /tmp/server.c

COPY server/nginx/nginx.conf /etc/nginx/nginx.conf

COPY start.sh /usr/local/bin/start.sh

EXPOSE 81

USER www-data

HEALTHCHECK --interval=30s --timeout=5s --retries=3 \
    CMD curl -fsS http://127.0.0.1:81/status >/dev/null || exit 1

CMD ["/bin/sh", "/usr/local/bin/start.sh"]