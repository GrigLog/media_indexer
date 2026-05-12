# media_indexer

`media_indexer` периодически обходит каталог, находит мультимедийные файлы и группирует их в JSON:

```json
{"audio":["music/song.mp3"],"images":["photo.jpg"],"video":["movie.mpg"]}
```

Пути в JSON записываются относительно сканируемого каталога. Расширения сравниваются без учета регистра.

## Сборка

```bash
cmake -S . -B build && cmake --build build
```

## Запуск

```bash
./build/media_indexer
```

По умолчанию приложение сканирует `$HOME` раз в 60 секунд и атомарно обновляет файл `$HOME/.media_files`. Можно задать каталог и периодичность:

```bash
./build/media_indexer --path /home/user/media --interval 10
```

Можно также включить HTTP-режим. В нем программа не создает и не обновляет файл `$HOME/.media_files`, а актуальный статус доступен по адресу `http://localhost:1234/media_files`:

```bash
./build/media_indexer --http
curl http://localhost:1234/media_files
```

Справка:

```bash
./build/media_indexer --help
```

## Поддерживаемые расширения

- audio: `.mp3`, `.wav`, `.flac`, `.ogg`, `.aac`, `.m4a`
- video: `.mp4`, `.mkv`, `.avi`, `.mov`, `.mpg`, `.mpeg`, `.webm`
- images: `.jpg`, `.jpeg`, `.png`, `.gif`, `.bmp`, `.webp`, `.tiff`
