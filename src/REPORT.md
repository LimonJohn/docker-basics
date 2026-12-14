# Отчёт по проекту DO5
Выполнил: LimonJohn


## Part 1. Готовый докер
- Взять официальный докер-образ с **nginx** и выкачать его при помощи `docker pull`.
  ```bash
  sudo docker pull nginx
  ```

- Проверить наличие докер-образа через `docker images`.
  ```bash
  sudo docker images
  ```

- Создать и запустить контейнер на основе образа через `docker run -d [image_id|repository]`.
  ```bash
  sudo docker run -d nginx
   ```

- Проверить, что контейнер запустился через `docker ps`.
  ```bash
  sudo docker ps
   ```
  ![docker nginx pull,run](screenshots/pt1_docker_run.png "Пункты от 'docker pull nginx' до 'docker ps'")

- Посмотреть информацию о контейнере через `docker inspect [container_id|container_name]`.
  ```bash
  sudo docker inspect b3ccfa204a77
  sudo docker ps -s
   ```
  ![docker inspect nginx](screenshots/pt1_docker_inspect_nginx1.png "docker inspect")
  ![docker inspect nginx](screenshots/pt1_docker_inspect_nginx2.png "docker inspect")
  ![docker inspect nginx](screenshots/pt1_docker_inspect_nginx3.png "docker inspect")
  ![docker inspect nginx](screenshots/pt1_docker_inspect_nginx4.png "docker inspect")
  ![docker ps -s](screenshots/pt1_docker_ps.png "docker ps -s")

- По выводу команды определить и поместить в отчёт размер контейнера, список замапленных портов и ip контейнера.  
  - **Размер контейнера:**  
    - Виртуальный размер (образ): 183 MB
    - Слой записи (изменения): 81.9 kB
    - Общий размер: 183 MB + 81.9 kB  
  - **Замапленные порты:**  
    - нет (пустой массив "PortBindings")
  - **IP-адрес:** 
    - 172.17.0.2

- Остановить докер контейнер через `docker stop [container_id|container_name]`.
  ```bash
  sudo docker stop b3ccfa204a77
  ```

- Проверить, что контейнер остановился через `docker ps`.
  ```bash
  sudo docker ps
  ```
  ![docker stop](screenshots/pt1_docker_stop.png "docker stop & docker ps")

- Запустить докер с портами 80 и 443 в контейнере, замапленными на такие же порты на локальной машине, через команду *run*.
  ```bash
  sudo docker run -d -p 80:80 -p 443:443 nginx
  ```  
  ![docker run ports](screenshots/pt1_docker_run_ports.png "docker run -d -p 80:80 -p 443:443 nginx")

- Проверить, что в браузере по адресу *localhost:80* доступна стартовая страница **nginx**.
  ![localhost:80](screenshots/pt1_nginx_startpage.png "Стартовая страница **nginx** по адресу *localhost:80*")  
- Перезапустить докер контейнер через `docker restart [container_id|container_name]`.
  ```bash
  sudo docker restart b3ccfa204a77
  ```

- Проверить любым способом, что контейнер запустился.
  ```bash
  sudo docker ps
  ```
  ![docker restart](screenshots/pt1_docker_restart.png "docker restart & docker ps")

## Part 2. Операции с контейнером
- Прочитать конфигурационный файл *nginx.conf* внутри докер контейнера через команду *exec*.
  ```bash
  sudo docker exec 759f2210c207 cat /etc/nginx/nginx.conf
  ```
  ![nginx.conf](screenshots/pt2_st_nginx_cfg.png "default nginx.conf")

- Создать на локальной машине файл *nginx.conf*.
  ```bash
  vi nginx.conf
  ```

- Настроить в нем по пути */status* отдачу страницы статуса сервера **nginx**.
  ![new nginx.conf](screenshots/pt2_new_nginx_cfg.png "new nginx.conf")
  ```nginx
  user  nginx;
  worker_processes  auto;

  error_log  /var/log/nginx/error.log notice;
  pid        /run/nginx.pid;


  events {
      worker_connections  1024;
  }


  http {
      include       /etc/nginx/mime.types;
      default_type  application/octet-stream;

      log_format  main  '$remote_addr - $remote_user [$time_local] "$request" '
                        '$status $body_bytes_sent "$http_referer" '
                        '"$http_user_agent" "$http_x_forwarded_for"';

      access_log  /var/log/nginx/access.log  main;

      sendfile        on;
      keepalive_timeout  65;

      server {
          listen 80;
          server_name localhost;
          index index.html;
          location /status {
              stub_status;
          }
      }
  }
  ```

- Скопировать созданный файл *nginx.conf* внутрь докер-контейнера через команду `docker cp`.
  ```bash
  sudo docker cp ~/nginx.conf 759f2210c207:/etc/nginx/nginx.conf
  ```

- Перезапустить **nginx** внутри докер-контейнера через команду *exec*.
  ```bash
  sudo docker exec 759f2210c207 nginx -s reload
  ```
  ![copy & reload](screenshots/pt2_copy_reload.png "copy & reload")

- Проверить, что по адресу *localhost:80/status* отдается страничка со статусом сервера **nginx**.
  ![browser check](screenshots/pt2_browser1.png "Проверка странички в браузере")
- Экспортировать контейнер в файл *container.tar* через команду *export*.
  ```bash
  sudo docker export 759f2210c207 > ~/container.tar
  ```
- Остановить контейнер.
  ```bash
  sudo docker stop 759f2210c207
  ```

- Удалить образ через `docker rmi [image_id|repository]`, не удаляя перед этим контейнеры.
  ```bash
  sudo docker rmi nginx
  sudo docker rmi -f nginx
  ```
  ![export-rmi](screenshots/pt2_export.png "Пункты от экспорта до удаления образа")

- Удалить остановленный контейнер.
  ```bash
  sudo docker rm 759f2210c207
  ```

- Создать образ из файла container.tar через команду *import*.
  ```bash
  sudo docker import ~/container.tar nginx:imported
  ```

- Создать и запустить контейнер на основе импортированного образа.
  ```bash
  sudo docker run -d -p 80:80 -p 443:443 --name server nginx:imported nginx -g "daemon off;"
  ```
  ![import-run](screenshots/pt2_import.png "Пункты от импорта до запуска контейнера")

- Проверить, что по адресу *localhost:80/status* отдается страничка со статусом сервера **nginx**.
  ![browser check](screenshots/pt2_browser2.png "Проверка странички в браузере")
- Полезные команды:  
  + Проверка конфига nginx `sudo docker exec 759f2210c207 nginx -t`
  + Проверка status page внутри контейнера `curl -s http://172.17.0.2:80/status`
  
## Part 3. Мини веб-сервер 
- Установить на VM
  ```bash
  sudo apt update && sudo apt install -y gcc make nginx spawn-fcgi libfcgi-dev
  ```
- Написать мини-сервер на **C** и **FastCgi**, который возвращает страничку `Hello, World!`.
  Исходный код *server.c* (`src/server/server.c`):  
  Цикл `FCGI_Accept` обрабатывает входящие FastCGI-запросы, в ответ отдаётся заголовок и строка `Hello, World!`:
  ```c
  #include "fcgi_stdio.h"

  int main(void)
  {
      while (FCGI_Accept() >= 0)
      {
          printf("Content-Type: text/plain\r\n\r\nHello, World!");
      }
      return 0;
  }
  ```

- Собрать сервер и запустить через *spawn-fcgi* на порту 8080.
  ```bash
  gcc -o server server.c -lfcgi
  spawn-fcgi -p 8080 -f ./server
  ```
  ![server build & spawn-fcgi](screenshots/pt3_server.png "Сборка сервера и запуск через spawn-fcgi")

- Написать свой *nginx.conf*, проксирующий запросы с 81 порта на *127.0.0.1:8080* (`src/server/nginx/nginx.conf`).
  Сервер говорит по протоколу FastCGI, поэтому в конфиге используется `fastcgi_pass`, а не `proxy_pass` (обычная HTTP-проксировка упала с 502, т.к. FastCGI-апп не понимает `GET / HTTP/1.1`):
  ```nginx
  worker_processes auto;

  events {
      worker_connections  1024;
  }

  http {
      include       /etc/nginx/mime.types;
      default_type  application/octet-stream;

      sendfile        on;
      keepalive_timeout  65;

      server {
          listen 81;
          server_name localhost;

          location / {
              fastcgi_pass 127.0.0.1:8080;
              include /etc/nginx/fastcgi_params;
          }
      }
  }
  ```

- Запустить локально **nginx** с написанной конфигурацией.
  ```bash
  sudo nginx -t -c ~/part3/nginx.conf
  sudo nginx -c ~/part3/nginx.conf
  curl -s localhost:81
  ```
  ![nginx -t и запуск + curl](screenshots/pt3_nginx_start.png "Проверка конфигурации и запуск nginx + проверка curl'ом")

- Проверить, что в браузере по *localhost:81* отдается страничка сервера.  
  (Через проброс порта 81 в VirtualBox)  
  ![localhost:81](screenshots/pt3_browser.png "Мини-веб-сервер по адресу localhost:81")

- Положить файл *nginx.conf* по пути *./nginx/nginx.conf* (`src/server/nginx/nginx.conf`)

## Part 4. Свой докер
- Написать свой докер-образ, который собирает исходники мини-сервера из [Части 3](#part-3-мини-веб-сервер), запускает его на 8080, копирует внутрь образа *./nginx/nginx.conf* и запускает **nginx**.  
  Базовый образ - `debian:13` (единообразно с рабочей VM). Сборка исходника и установка пакетов выполнены **одной** инструкцией `RUN`:
  ```dockerfile
  FROM debian:13

  COPY server/server.c /tmp/server.c

  RUN apt-get update && \
      DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
          nginx spawn-fcgi libfcgi-dev gcc libc6-dev && \
      gcc -o /usr/local/bin/server /tmp/server.c -lfcgi && \
      rm -rf /var/lib/apt/lists/* /tmp/server.c

  COPY server/nginx/nginx.conf /etc/nginx/nginx.conf

  COPY start.sh /usr/local/bin/start.sh

  EXPOSE 81

  CMD ["/bin/sh", "/usr/local/bin/start.sh"]
  ```
  Исходник кладётся во временный `/tmp/server.c`, компилируется и удаляется - в образ попадает только готовый бинарник.  
  `CMD` в exec-форме через скрипт `start.sh`, чтобы не лезли ошибки:
  ```sh
  #!/bin/sh
  set -e

  spawn-fcgi -p 8080 -f /usr/local/bin/server
  exec nginx -g "daemon off;"
  ```
  `spawn-fcgi` запускает FastCGI-сервер как фоновый процесс и завершается сам, отдавая управление оболочке. `exec nginx -g "daemon off;"` не создаёт фоновый процесс, а замещает оболочку процессом nginx: nginx становится PID1 контейнера и держит его живым.

- Собрать докер-образ через `docker build`, указав имя и тег, и проверить через `docker images`.
  ```bash
  sudo docker build -t web-server ~/part4/
  sudo docker images
  ```
  ![docker build web-server](screenshots/pt4_build.png "docker build -t web-server и проверка docker images")

- Запустить собранный образ с маппингом портов и маппингом папки *./nginx* внутрь контейнера.
  ```bash
  sudo docker run -d -p 80:81 --name web-server \
      -v ~/part4/server/nginx/nginx.conf:/etc/nginx/nginx.conf \
      web-server
  ```
  Монтируется **файл конфига**, а не вся папка `./nginx`: 
  bind-mount папки целиком перекрывает `/etc/nginx` образа, и все файлы, которых нет в хостовой папке (в том числе `mime.types`), исчезают из контейнера. Так как конфиг содержит `include /etc/nginx/mime.types;`, отсутствие файла не позволило бы nginx стартовать.  
  ![docker run web-server](screenshots/pt4_run.png "docker run -p 80:81 с маунтом nginx.conf и docker ps")

- Проверить, что по *localhost:80* доступна страничка мини-сервера.
  ![localhost:80](screenshots/pt4_browser.png "Страничка мини-сервера по адресу localhost:80")

- Дописать в *./nginx/nginx.conf* проксирование странички */status* (статус сервера **nginx**) и пересобрать образ/перезапустить контейнер.  
  В `server/nginx/nginx.conf` добавлен `location /status`:
  ```nginx
  location / {
      fastcgi_pass 127.0.0.1:8080;
      include /etc/nginx/fastcgi_params;
  }

  # Part 4: проксирование /status (статус сервера nginx)
  location /status {
      stub_status;
  }
  ```
  Файл примонтирован, поэтому правка на хосте → конфиг в контейнере, после рестарта контейнер подхватывает новый конфиг без пересборки образа:
  ```bash
  sudo docker restart web-server
  ```
  ![nginx.conf с /status](screenshots/pt4_nginx_conf.png "nginx.conf с добавленным location /status")

- Проверить, что по *localhost:80/status* отдается страничка со статусом **nginx**.
  ![localhost:80/status](screenshots/pt4_status.png "Статус сервера nginx по адресу localhost:80/status")

## Part 5. Dockle
  - Установить **dockle** (из GitHub releases):  
    ```bash
    curl -sL -o /tmp/dockle.deb https://github.com/goodwithtech/dockle/releases/download/v0.4.15/dockle_0.4.15_Linux-64bit.deb
    sudo dpkg -i /tmp/dockle.deb
    dockle --version
    ```

  - Просканировать образ из предыдущего задания через `dockle [image_id|repository]`  
    ```bash
    sudo dockle web-server
    ```
    Результат первого скана:
    ![dockle первый скан](screenshots/pt5_scan1.png "Первый скан образа web-server")

  - Исправить образ так, чтобы при проверке через **dockle** не было ошибок и предупреждений

  Для этого образ собран **заново**: использован конкретный тег `v1`, процесс в контейнере
  запускается не от `root`, добавлен HEALTHCHECK.

  ```dockerfile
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
  ```

  Что именно было исправлено:

  - **CIS-DI-0001** (в предупреждениях) - процессы больше не запускаются от `root` - добавлен  
    `USER www-data`, а `nginx` получил право открывать порт ниже 1024 через
    `setcap cap_net_bind_service=+ep /usr/sbin/nginx` (`/etc/nginx/nginx.conf` для не-рута
    дополнительно использует `pid /tmp/nginx.pid;`).  
    Директории журналов и временных файлов
    (`/var/log/nginx`, `/var/cache/nginx`, `/var/lib/nginx`) отданы пользователю `www-data`, чтобы
    nginx мог их создавать и писать
  - **DKL-DI-0006** - вместо тега `latest` собран образ `web-server:v1`
  - **CIS-DI-0006** - добавлен `HEALTHCHECK`: контейнер проверяет себя
    запросом к `/status`

  Пересборка с включённой проверкой подписей образов (Content trust) и финальная проверка:

  ```bash
  sudo DOCKER_CONTENT_TRUST=1 docker build --progress=plain -t web-server:v1 ~/part4/
  sudo dockle web-server:v1
  ```

  Результат финального скана - **ошибок и предупреждений нет** (уровни `FATAL`/`WARN` отсутствуют,
  `dockle` завершается с кодом 0):
  ![dockle финальный скан](screenshots/pt5_scan_final.png "Финальный скан образа web-server:v1")

  В выводе остаются только сообщения уровня **INFO**:

  - `CIS-DI-0005` - проверка подписей задаётся на стороне хоста (окружение `DOCKER_CONTENT_TRUST=1`)
    и не может быть зафиксирована в самом образе, поэтому dockle показывает её как информационное
    сообщение. Она включена в команду сборки выше.
  - `CIS-DI-0008` - в базовой системе остаются утилиты с setuid/setgid битами (`passwd`, `su`,
    `mount` и т. п. - компоненты Debian). Они не являются ошибкой или предупреждением dockle, а лишь
    напоминанием проверить их безопасность; осознанно оставлены без изменений.

## Part 6. Базовый Docker Compose
  Part 6 состоит из двух сервисов:
  - **server** - приложение из [Части 5](#part-5-инструмент-dockle) (`web-server:v1`), работает
    только во внутренней сети compose без публикации портов наружу;
  - **nginx** - прокси: принимает запросы снаружи на порту 8080 и пересылает их на 81 порт сервера;
    наружу со 80 порта хоста открыт именно порт 8080 прокси.

  `docker-compose.yml`:

  ```yaml
  # Без version: в Docker Compose v2 (команда `docker compose`) поле `version`
  # устарело и игнорируется - формат всегда читается как актуальный

  services:
    # Сервис 1 - наше приложение из Части 5: FastCGI-сервер + nginx на порту 81
    server:
      build:                      # собирается из локального Dockerfile (образ из Части 5)
        context: .
        dockerfile: Dockerfile
      image: web-server:v1
      container_name: web-server
      # Политика перезапуска: пересоздать контейнер после сбоя или ребута
      restart: unless-stopped
      # Сервис работает только внутри сети
      networks:
        - internal
      sysctls:
        # Сдвигаем нижнюю границу "привилегированных" портов до 81
        # Это альтернатива setcap из Dockerfile (setcap остаётся запасным вариантом)
        - net.ipv4.ip_unprivileged_port_start=81

    # Сервис 2 - nginx-прокси: отдаёт наружу порт 8080 и шлёт всё на 81 сервера
    nginx:
      image: nginx:latest
      container_name: nginx-proxy
      restart: unless-stopped
      depends_on:
        - server                 # стартует после того, как поднялся сервер
      ports:
        # Единственное окно наружу: localhost:80 (хост) → 8080 этого контейнера
        - "80:8080"
      volumes:
        # Конфиг прокси монтируем в conf.d; nginx здесь не собирается - тянется из реестра
        - ./nginx-proxy.conf:/etc/nginx/conf.d/default.conf:ro
      networks:
        # Прокси висит на двух сетях: internal - чтобы обращаться к серверу по имени
        # (proxy_pass http://server:81), и обычной bridge - чтобы публикация порта
        # 80:8080 работала (в internal-сети Docker не мапит порты на хост)
        - internal
        - proxy

  # Сеть "internal": у неё нет внешнего интерфейса (internal: true), поэтому наружу
  # не выходит ни один пакет. В ней живёт только приложение - контейнеры видят друг
  # друга по именам сервисов, но доступа извне и в интернет у сети нет.
  networks:
    internal:
      internal: true
    # Bridge-сеть: через неё nginx-прокси публикует свой порт на хост.
    # Прокси - единственная точка входа извне.
    proxy:
      driver: bridge
  ```

  Конфиг прокси-контейнера (`nginx-proxy.conf`):

  ```nginx
  server {
      listen 8080;
      server_name localhost;

      location / {
          proxy_pass http://server:81;
          proxy_set_header Host $host;
          proxy_set_header X-Real-IP $remote_addr;
      }
  }
  ```

  Остановив старые контейнеры, собираем и запускаем проект. `docker compose build` собирает
  `server` из локального Dockerfile, а `nginx` подтягивается из реестра (`nginx:latest`):

  ```bash
  sudo docker rm -f web-server server
  sudo systemctl stop nginx      # системный nginx занимал 80 порт хоста
  cd ~/part6
  sudo docker compose build
  sudo docker compose up -d
  sudo docker compose ps
  ```

  Результат `docker compose ps`:

  ```
  NAME          IMAGE           COMMAND                  SERVICE   STATUS                    PORTS
  nginx-proxy   nginx:latest    "/docker-entrypoint.…"   nginx      Up 55 seconds            80/tcp, 0.0.0.0:80->8080/tcp, [::]:80->8080/tcp
  web-server    web-server:v1   "/bin/sh /usr/local/…"   server     Up 57 seconds (healthy)   81/tcp
  ```

  *localhost:80* отдаёт нашу страничку через цепочку
  80 (хост) → 8080 (прокси) → 81 (сервер):

  ![localhost:80 в браузере](screenshots/pt6_browser.png "Проект docker compose: localhost:80 отдаёт Hello, World!")
