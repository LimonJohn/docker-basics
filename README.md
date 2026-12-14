# Docker basics: images, containers, Compose and security

[Русская версия](README.ru.md)

Docker lab with six parts: official nginx image, container operations, a mini C web server, a custom Dockerfile, Dockle and Docker Compose.

The report contains commands, explanations and screenshots. Original assignment files and School 21 materials are not included; some task wording remains in the report.

## Overview

- Official nginx image: pull, run, inspect, ports and status page.
- Container operations: exec, copy, restart, stop, export/import.
- Mini web server in C with FastCGI.
- Custom nginx image: non-root user, setcap, HEALTHCHECK and explicit configuration.
- Security scan with Dockle.
- Compose stack with an internal network and nginx reverse proxy.

## Results

- Six parts completed; commands and screenshots are in `src/REPORT.md`.
- The custom image runs as a non-root user and exposes a health check.
- The final Dockle scan passes with code 0; only INFO notices remain.
- The Compose stack exposes only nginx; the application is isolated in an internal network.

## Repository layout

```text
.
├── LICENSE
├── NOTICE
└── src
    ├── Dockerfile
    ├── docker-compose.yml
    ├── nginx-proxy.conf
    ├── start.sh
    ├── server
    ├── REPORT.md
    └── screenshots
```

## Quick start

```bash
cd src
docker compose up -d --build
curl -I http://localhost
docker compose down
```

If port 80 is busy, stop the system nginx or change the published port.

## Limitations

- Lab environment, not production.
- Images and nginx configuration are demo assets.
- Original assignment files and School 21 materials are not included; some task wording remains in the report.

## Documentation

Detailed report: [`src/REPORT.md`](src/REPORT.md).

## License

MIT for the original configuration and report text. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
