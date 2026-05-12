# media_indexer

`media_indexer` периодически обходит каталог, находит мультимедийные файлы и группирует их в JSON:

```json
{"audio":["music/song.mp3"],"images":["photo.jpg"],"video":["movie.mpg"]}
```

Пути в JSON записываются относительно сканируемого каталога. Расширения сравниваются без учета регистра.

## Сборка

```bash
cmake -S . -B build
cmake --build build
```

Проект собирается как C++20-приложение. Зависимость `nlohmann/json` добавлена в репозиторий как header-only файл.

## Запуск

По умолчанию приложение сканирует `$HOME` раз в 60 секунд и атомарно обновляет файл `$HOME/.media_files`:

```bash
./build/media_indexer
```

Можно задать каталог и периодичность:

```bash
./build/media_indexer --path /home/user/media --interval 10
```

HTTP-режим не создает и не обновляет файл `$HOME/.media_files`. Последний результат доступен по адресу `http://localhost:1234/media_files`:

```bash
./build/media_indexer --path /home/user/media --interval 10 --http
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
