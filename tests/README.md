# 测试子工程

这是数据结构综合实训的测试与集成工作区。目标是把游戏规则、核心算法、可复现的测试联系起来，方便课程汇报，而不是搭建复杂的测试平台。

接手项目的同学或 Agent 请先阅读 [AGENTS.md](AGENTS.md) 和 [STATUS.md](STATUS.md)。全量验收清单见 [05_testing.md](../docs/05_testing.md)，规则见 [游戏设计](../docs/game_design.md) 与 [待定事项](../docs/06_decisions.md)。

## 核心方法

| 方法 | 具体做法 |
|---|---|
| 固定用例 | 手工设计可解释的棋盘，验证无效交换、交叉匹配、连续级联、边界格 |
| 性质检查 | 检查无效交换不变、下落保序、覆盖去重、稳定性、撤销与复现 |
| 独立参考算法 | 用简单直观的实现验证普通匹配和下落，后端到位后对拍 |
| 随机测试 | 固定种子，生成不同棋盘和操作，失败时保存反例 |
| 性能实验 | 后期测量真实算法耗时与级联开销，结合复杂度解释 |

重点是性质检查与对拍，其余服务于实际验证。不要求研究完整形式化系统、变异测试或复杂框架。

## 目录

```text
tests/
  AGENTS.md                 接手指引
  STATUS.md                 当前进度和下一步
  CMakeLists.txt             独立构建
  contract_check.cpp         已有公共接口编译检查
  reference/plain_rules.hpp 普通匹配与下落参考算法
  fixtures/plain_cases.hpp  固定测试棋盘
  unit/reference_smoke.cpp  参考算法自检
  randomized/README.md      随机测试约定
  integration/README.md     正式后端接入说明
  evidence/README.md        测试证据与缺陷记录模板
```

## 运行

在仓库根目录执行，需 CMake 与 C++17 编译器，不依赖 Qt 或第三方测试库。

```sh
cmake -S tests -B build/tests
cmake --build build/tests --config Debug
ctest --test-dir build/tests -C Debug --output-on-failure
```

现有根 CMake 工程仍保持原样，只运行公共接口检查。上面的命令运行独立测试子工程。后端接入时再与组员协调统一 CMake，不必现在改动。

目前能运行的是参考算法自检及公共接口检查，不能据此宣称真实游戏测试通过。正式测试须调用实际后端，不能把 mock 或参考模型当作被测对象。
