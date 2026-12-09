<div align="center">
  <img src="./src/rsised/images/icons/car-48.png" alt="Логотип RSiSed" width="48"/>
  <h1>RSiSed</h1>
</div>

[English](README.md) | **Русский**

RSiSed — приложение для расстановки сил и средств при пожаре.

## Возможности
<!-- При необходимости добавьте краткий список возможностей -->

## Сборка

> **Полное руководство по сборке:** требования к тулчейну, зависимости дистрибутива, отчёты о покрытии и документация — см. [BUILDING.md](BUILDING.md).

### CMake

Использует системный Qt 6.

**Linux:**

```bash
cmake --preset linux-debug      # или linux-release / linux-profile
cmake --build --preset linux-debug
ctest --preset linux-debug
```

**Windows:** пресеты `win-msvc-release` (Visual Studio + Ninja) и `win-mingw-release`.

Промежуточные файлы находятся в `build-cmake/<preset>/`; итоговые артефакты — в `bin/<os>/<config>/` и `lib.<os>/`. Дерево исходников остаётся чистым, специальные настройки IDE не требуются.

**Документация** (требуется doxygen):

```bash
cmake --build --preset linux-release --target docs
# результат: doc/dev/dox/html
```

**Покрытие тестами** (требуется lcov; только профильная сборка):

```bash
cmake --build --preset linux-profile --target coverage
# отчёт: coverage/html/index.html
```

## Пакеты

Готовые пакеты приложены к каждому [релизу на GitHub](https://github.com/ViktorAH14/rsised/releases):

- Linux: архив `tar.gz` и пакет `.deb`
- Windows: NSIS-инсталлятор (самодостаточный, установка Qt не требуется)
- Arch Linux: сгенерированный `PKGBUILD` (см. ниже)

**Arch Linux (в стиле AUR):** скачайте `PKGBUILD` из релиза,
положите его в отдельный каталог и выполните `makepkg -si`. `PKGBUILD`
собирает пакет из тега релиза этого репозитория.

## Установка

Проект поддерживает стандартный рабочий процесс установки CMake
(`make install` / `cmake --install`).

**Linux:**

```bash
cmake --preset linux-release
cmake --build --preset linux-release
cmake --install build-cmake/linux-release --prefix /usr/local
```

При этом устанавливаются:

- исполняемый файл `rsised` — в `<prefix>/bin`
- запись `rsised.desktop` — в `<prefix>/share/applications`
- регистрация MIME-типа файлов проектов — в `<prefix>/share/mime/packages/`
  (файловые менеджеры будут предлагать RSiSed для файлов `.rse`)
- значки приложения — в `<prefix>/share/icons/hicolor/`

После установки приложение появится в меню рабочего стола; запустить его
можно командой `rsised` или из списка приложений.

**Произвольный префикс:** укажите `--prefix <путь>` (или
`-DCMAKE_INSTALL_PREFIX=<путь>` на этапе конфигурирования), чтобы установить
приложение в любое место — например, `--prefix ~/.local` для установки в
домашний каталог без прав root.

**Файловые ассоциации:** пакеты `.deb` и pacman обновляют базы desktop-файлов
и MIME автоматически через хуки пакетного менеджера. После ручного
`cmake --install` обновите базу MIME один раз, чтобы файловые менеджеры
распознавали файлы `.rse`:

```bash
update-mime-database <префикс>/share/mime
# например, ~/.local/share/mime для установки в домашний каталог
```

**Удаление:** CMake генерирует манифест установки:

```bash
cmake --install build-cmake/linux-release --prefix /usr/local
xargs rm < build-cmake/linux-release/install_manifest.txt   # ручное удаление
```

(При необходимости позже можно добавить цель `uninstall`.)

**Windows:** соберите с пресетом `win-msvc-release` или `win-mingw-release`;
исполняемый файл автоматически получает версию и значок (генерируемый
`rsised.rc`). Инсталлятор NSIS, создаваемый командой
`cmake --build --preset win-msvc-release --target package`, разворачивает
рантайм Qt (DLL, плагины) рядом с исполняемым файлом, поэтому установленное
приложение работает на машинах без установленного Qt.

## Участие в проекте

Рады вашему вкладу! Прежде чем заводить Issue или отправлять Pull Request, прочитайте [CONTRIBUTING.md](CONTRIBUTING.md). Там описано:

- Как выбрать подходящий шаблон для Issues и PR.
- Требования к кроссплатформенной проверке (Linux/Windows).
- Рекомендации по Qt: layout'и без жёстких пикселей, CMake-пресеты, исправления производительности.

## Отчёты об ошибках

Об ошибках сообщайте через [GitHub Issues](https://github.com/ViktorAH14/rsised/issues).

## Pull Requests

Предлагайте изменения через [GitHub Pull Requests](https://github.com/ViktorAH14/rsised/pulls).

## Лицензия

**RSiSed** — свободное программное обеспечение: вы можете распространять его
и/или изменять на условиях Стандартной общественной лицензии GNU
(GNU General Public License), опубликованной Фондом свободного
программного обеспечения; либо версия 3 лицензии, либо (по вашему выбору)
любая более поздняя версия.

**RSiSed** распространяется в надежде, что он будет полезным,
но БЕЗ КАКИХ-ЛИБО ГАРАНТИЙ; даже без подразумеваемой гарантии
КОММЕРЧЕСКОЙ ПРИГОДНОСТИ или ПРИГОДНОСТИ ДЛЯ КОНКРЕТНОЙ ЦЕЛИ.
Подробнее см. в [Стандартной общественной лицензии GNU](https://www.gnu.org/licenses/gpl-3.0.ru.html).

Вместе с этой программой должна распространяться копия Стандартной
общественной лицензии GNU. Если её нет, см. <https://www.gnu.org/licenses/>.
