# CONTRIBUTING — How to Contribute to the Project

Welcome! This document explains how to properly create Issues and Pull Requests in the RSiSed project (Qt C++).

## Reporting Issues

Before creating an Issue, check if a similar one already exists. If not, choose the template that best describes the problem. This saves time for the team and speeds up triage.

### Available Issue Templates

- **[Bug]: Application Bug** — something is not working as expected.
- **[Feature]: New Feature Request** — a request to add new functionality.
- **[Build]: Build System Issue** — problems with CMake configuration, compiler settings, or CI builds.
- **[Dependencies]: Dependency Update** — updating Qt, third-party libraries, or submodules.
- **[Task]: Internal Task** — refactoring, tech debt, and other internal work.
- **[Migrate]: Migration Issue** — problems during migration (Qt 5→6, qmake→CMake, OS port, etc.).
- **[Perf]: Performance Regression** — slowdowns, dropped FPS, increased load times.
- **[Test]: Test Problem** — failing or flaky Qt tests.
- **[UI]: Layout / Scaling Issue** — clipped text, incorrect layout, DPI problems.
- **[Docs]: Documentation Issue** — inaccuracies, outdated instructions, improvement suggestions.

> **Tip:** When creating an Issue, always fill in the environment fields (OS, Qt, compiler) and reproduction steps. This is critical for Qt projects where behavior can differ between Linux and Windows.

---

## Submitting Pull Requests

We use specialized PR templates to make reviews predictable and high-quality. **Always choose the template matching the task type.**

### How to Choose a PR Template

When creating a PR, GitHub will offer a list of templates. Pick the one that matches the Issue type (or the type of change if there's no Issue):

| Task / Change Type | PR Template | Template Path |
|--------------------|-------------|---------------|
| Bug fix | `bug_fix.md` | `.github/PULL_REQUEST_TEMPLATE/` |
| New feature | `feature.md` | `.github/PULL_REQUEST_TEMPLATE/` |
| Build system, flags, CI | `build_change.md` | `.github/PULL_REQUEST_TEMPLATE/` |
| Dependency update | `dependency_update.md` | `.github/PULL_REQUEST_TEMPLATE/` |
| Refactoring, tech debt, CI | `internal_task.md` | `.github/PULL_REQUEST_TEMPLATE/` |
| Migration (Qt 5→6, qmake→CMake, etc.) | `migration.md` | `.github/PULL_REQUEST_TEMPLATE/` |
| Performance fix | `performance_fix.md` | `.github/PULL_REQUEST_TEMPLATE/` |
| Test fix / improvement | `test_fix.md` | `.github/PULL_REQUEST_TEMPLATE/` |
| Layout / scaling / styles fix | `ui_layout_change.md` | `.github/PULL_REQUEST_TEMPLATE/` |
| Documentation update | `docs_update.md` | `.github/PULL_REQUEST_TEMPLATE/` |
| Generic (if none match) | `pull_request_template.md` | `.github/` |

> **Important:** Do not use the generic template if a specialized one fits. Specialized templates include the right checklists and sections (e.g., performance measurements, before/after screenshots, DPI testing) that are essential for a smooth review.

---

## Build Systems

The project is built with **CMake only**:

- **CMake** (`CMakeLists.txt` + `CMakePresets.json`) — the only supported workflow, using the system Qt 6 (found via `find_package`; no vendoring, no vcpkg).

Rules:

- **Build-system changes must be verified with the provided presets** (`linux-debug`, `linux-release`, `linux-profile`, `win-msvc-release`, `win-mingw-release`).
- **The version format is defined by `cmake/Version.cmake`** and is derived from git tags.
- Final artifacts go to `bin/<os>/<config>/`, `lib.<os>/`; intermediate files live in the build directory and must not pollute the source tree.
- **Packaging assets live in `packaging/`** (`PKGBUILD.in`, `rsised.desktop.in`, `rsised-mime.xml`, icons). Install rules are defined per-target in `CMakeLists.txt`; a manual `cmake --install` may require `update-mime-database <prefix>/share/mime` afterwards (see README).

## Releases and Packaging

Releases are fully automated — **do not build or attach packages manually**:

- Pushing a tag `vX.Y.Z` (from `main`, after merge) triggers the release workflow, which builds distributable packages for Linux (`tar.gz`, `.deb`) and Windows (NSIS installer with the deployed Qt runtime).
- The workflow also regenerates the Arch `PKGBUILD` with the release version and publishes the GitHub Release with auto-generated notes, attaching the packages and the `PKGBUILD`.
- Package changes therefore go through the usual PR flow: edit `packaging/` templates and CMake install rules, verify locally with `cmake --build --preset <preset> --target package`, and let CI/CD confirm the rest.

## Branches and Commits

The project uses [GitHub Flow](https://docs.github.com/en/pull-requests/collaborating-with-pull-requests/proposing-changes-to-your-project-with-pull-requests/github-flow):
a single long-lived branch `main`, which is always deployable.

- Create a short-lived branch **from `main`** for every change.
- Open a PR **to `main`**; merges use **squash** to keep history linear.
- Releases are marked with tags (`vX.Y.Z`) created from `main` —
  a clean version string is produced only when HEAD is exactly on a tag
  (see `cmake/Version.cmake`).

Name branches after the intent of the change:

- `feat/<topic>` — new functionality;
- `fix/<topic>` — bug fix;
- `build/<topic>` — build system changes;
- `docs/<topic>` — documentation only.
- `chore/<topic>` — housekeeping: CI, tooling, repo maintenance;
- `test/<topic>` — test-only changes.

We use [Conventional Commits](https://www.conventionalcommits.org/en/v1.0.0/): `feat:`, `fix:`, `build:`, `docs:`, `test:`, `chore:`, optionally with a scope (e.g., `feat(cmake):`). One logical change — one commit: do not mix build changes, documentation, and code fixes in a single commit.

---

## General Requirements for All PRs

Regardless of the template, follow these rules:

- **Link to an Issue.** In the PR body, reference the related Issue (e.g., `Closes #123`). This helps track progress and auto-close tasks after merge.
- **Test on Both Platforms.** The project is cross-platform (Linux and Windows); changes must be verified on both. Include results in the Verification section.
- **Keep PRs Focused.** One PR = one task. Split unrelated changes into separate PRs.
- **Avoid Hard-Coded Pixel Sizes.** In Qt apps, this often breaks scaling and DPI. Use layouts, stretch factors, and size policies instead.
- **Do Not Leave Disabled Tests.** If a test is flaky, don't use `QSKIP` without explanation. Instead, create a separate Issue to stabilize the test.
- **Commits and Messages.** Use conventional commits (see *Branches and Commits* above).

---

## Environment and Verification

We support:

- **OS:** Linux (Ubuntu 22.04+), Windows (10/11)
- **Qt:** 6.7+ (translations auto-embedding and app deployment scripts rely on the Qt 6.7 APIs; CI currently runs Qt 6.12)
- **Compilers:** GCC, Clang, MSVC
- **Build system:** CMake only (system Qt 6; no vendoring, no vcpkg)

### Pre-PR Checklist

Run this before submitting a PR:

```bash
# Build and tests (debug)
cmake --preset linux-debug && cmake --build --preset linux-debug && ctest --preset linux-debug

# Coverage report (lcov required; profile builds only)
cmake --preset linux-profile && cmake --build --preset linux-profile --target coverage

# Documentation (doxygen required)
cmake --build --preset linux-release --target docs
```

Expected results:

- All unit tests pass.
- The coverage report is generated at `coverage/html/index.html`.
- The documentation is generated at `doc/dev/dox/html`.

When verifying a PR, also pay attention to:

- CI builds (GitHub Actions) on all target platforms.
- Running the full test suite (`ctest` or Qt Test).
- Visual UI checks at different scales (100%, 200%) and resolutions.

---

## Review and Merge Process

1. **Create a PR** with the appropriate template and fill all required sections.
2. **Assign a reviewer** (if you know who owns the module) or leave unassigned — the team will pick it up in order.
3. **Respond to comments** and apply changes to the same PR (do not create a new one).
4. **Once approved**, the PR will be merged into the main branch.

If you have questions or aren't sure which template to choose, write in the Issue discussion or team chat. We'll help you pick the right format.

Thank you for your contribution! Together we're making RSiSed more stable and user-friendly.

---

## УЧАСТИЕ В ПРОЕКТЕ — Русскоязычная справка (кратко)

Ниже — краткая русскоязычная справка для быстрого старта. Основной текст выше — на английском, так как Issue и PR ведутся на английском.

- **Шаблоны Issue:** выбирайте подходящий тип (Bug, Feature, Migration, Perf, Test, UI, Docs, Task) — это ускоряет разбор.
- **Шаблоны PR:** всегда подбирайте шаблон под тип задачи. Специализированные шаблоны содержат нужные чеклисты (замеры, скриншоты, проверка DPI и т.д.).
- **Связь с Issue:** в теле PR указывайте связанный Issue (например, `Closes #123`) — это помогает отслеживать прогресс.
- **Проверка на двух платформах:** проект кроссплатформенный (Linux и Windows) — изменения нужно проверять на обеих ОС.
- **Система сборки:** только CMake (`CMakeLists.txt` + пресеты) со системным Qt 6. Любое изменение сборки проверяется через предоставленные пресеты.
- **Пакеты и ассеты:** шаблоны пакетов живут в `packaging/`; пакеты собираются автоматически CD-воркфлоу при пуше тега `vX.Y.Z` — вручную собирать и прикладывать их не нужно. Для проверки изменений пакетов локально используйте `cmake --build --preset <preset> --target package`.
- **Один PR — одна задача:** не смешивайте несвязанные правки в одном PR.
- **Модель ветвления:** GitHub Flow — единственная постоянная ветка `main`; рабочие ветки (`feat/`, `fix/`, `build/`, `docs/`, `chore/`, `test/`) создаются от `main` и вливаются в неё через PR с squash-мержем. Релизы — теги `vX.Y.Z` от `main`.
- **Избегайте жёстких размеров в пикселях:** в Qt-приложениях это частая причина проблем с масштабированием. Используйте layout'ы, stretch-факторы и size policies.
- **Не отключайте тесты без объяснения:** если тест нестабилен, лучше завести отдельный Issue на его стабилизацию.
- **Окружение:** поддерживаются Linux (Ubuntu 22.04+) и Windows (10/11), Qt 6.7+ (CI — Qt 6.12), компиляторы GCC/Clang/MSVC, сборка только через CMake (системный Qt 6).

Если у вас есть вопросы или не уверены, какой шаблон выбрать — напишите в обсуждение Issue или в чат команды. Мы поможем подобрать правильный формат.
