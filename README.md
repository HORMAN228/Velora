# Velora · 1.0.0

Переводчик для Windows 11 x64. Выбор из 14 языков, автоматический выбор между русским и английским по алфавиту, перевод по Ctrl + Enter и копирование результата.

![Макет Velora](Velora.png)

<a id="download"></a>
## Загрузка

[Скачать Velora.exe для Windows 11 x64](https://github.com/HORMAN228/Velora/raw/refs/heads/main/Velora.exe) · [ZIP](https://github.com/HORMAN228/Velora/raw/refs/heads/main/Velora-1.0.0-Win64.zip)

Запусти Velora.exe. Если скачан ZIP, сначала распакуй его.

Текст переводится через MyMemory. Сервис ограничивает объём запросов. Не отправляй конфиденциальные данные.

## Сборка

Понадобятся MinGW-w64 с POSIX threads, windres и заголовочные файлы nlohmann/json. В терминале MSYS2 UCRT64 выполни `bash build.sh`. Для проверки обработки HTML-сущностей выполни `g++ -std=c++17 test.cpp -o test.exe && ./test.exe`.

Файлы header.bmp и Velora.ico уже подготовлены для сборки. Макет и векторную графику можно заново создать скриптом art.py и экспортировать через Inkscape.
