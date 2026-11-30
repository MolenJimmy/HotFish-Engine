# HotFish Engine

对 Hazel 引擎的学习与复刻，并适当做了中文注释。

## 依赖

通过 Git 子模块引入：GLFW、glm、imgui、spdlog。

## 构建

1. 运行 `GenerateProject.bat`（使用 `vendor/bin/premake` 下的 Premake5 生成 vs2022 工程）。
2. 打开生成的 `.sln` 并编译。
