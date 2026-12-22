# raylib Web Demo

一个用 [raylib](https://www.raylib.com/) 编写的弹球小游戏,通过 Emscripten 编译为 WebAssembly,并借助 GitHub Actions 自动部署到 GitHub Pages。

## 玩法

- 移动鼠标或按 `←` / `→` 控制底部挡板接住小球
- 漏掉小球得分清零

## 本地开发

需要安装 CMake 与 Emscripten SDK(emsdk),并确保 `emcmake`、`emcc` 在 PATH 中。

```bash
emcmake cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
# 本地预览(HTTP 服务)
python3 -m http.server -d build 8000
```

浏览器打开 `http://localhost:8000/index.html`。

## 部署原理

1. `CMakeLists.txt` 通过 FetchContent 拉取 raylib 5.0,并用 Emscripten 工具链把 C 源码编译为 `index.html` + `index.js` + `index.wasm`。
2. `.github/workflows/deploy.yml` 在 push 到 `main` 时:配置 emsdk → 编译 → 上传 Pages 产物 → 部署到 GitHub Pages。
3. 仓库的 Pages 来源设置为 **GitHub Actions**。

每次把代码推送到 `main`,站点都会自动重新构建并发布。
