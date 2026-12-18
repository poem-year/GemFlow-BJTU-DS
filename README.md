# 宝石消消乐 · 数据结构综合实训
原仓库：happy_homework_of_BJTU（only for homework）。

本项目为 8×8 离线三消游戏，三人协作开发。目前处于 M0 工程准备阶段，尚未实现游戏。C++17；Qt Widgets 为建议方案，GUI 框架待确认。

## 开发入口
- [文档索引](docs/README.md)
- [游戏设计](docs/game_design.md)
- [架构规划](docs/01_architecture.md)
- [公共接口](docs/02_api.md)
- [类图与时序图](docs/03_class_diagram.md)
- [项目分工与计划](docs/04_project_management.md)
- [测试清单](docs/05_testing.md)
- [待确认规则](docs/06_decisions.md)

## 目录
```text
docs/           游戏设计及工程文档（Markdown + Mermaid）
include/gem/    公共接口
src/core/       游戏逻辑（后端）
src/storage/    关卡加载与存档
src/ui/         GUI（前端）
assets/         图片、音效等资源
config/         关卡配置
tests/          编译检查及后续测试
```

## 构建
需 C++17 编译器与 CMake。当前仅检查公共接口，不需 Qt。
```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build -C Debug --output-on-failure
```

## 协作
先确认 docs/06_decisions.md，再冻结 include/gem/contract.hpp。A 负责文档、测试与集成；B 后端；C 前端。独立任务分支开发，通过 PR 共同审核后合并到 main。图表直接写在 Markdown 中，由 GitHub 渲染，无需额外绘图工具。
