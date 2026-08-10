# ninja v1.10.2 を open watcom + ccwrap でビルド.

ninja が、まだ c++03 で書かれていた時代の v1.10.2 を
  open watcom c++ 2.0 beta(2026-8) + ccwrap
でビルドしてみるお試し。

前提: Open Watcom に PATH が通っていて、`INCLUDE` / `LIB` に ccwrap
(`ccwrap/watcom/std` と `ccwrap/watcom/lib/nt`) が入っていること。

```bat
cmake --preset watcom
cmake --build --preset watcom
ctest --preset watcom
```

`build_watcom.bat [preset]` が上の 3 行をまとめて実行する (既定 `watcom`)。
debug は `watcom-debug` 。
出力は `_build/<preset>/`。

preset を使わない場合:

```bat
cmake -S . -B _build/watcom -G "Watcom WMake" -DCMAKE_BUILD_TYPE=Release ^
      -DCMAKE_C_COMPILER=wcl386 -DCMAKE_CXX_COMPILER=wcl386 "-DCMAKE_CXX_FLAGS=-w3 -bt=nt"
cmake --build _build/watcom
ctest --test-dir _build/watcom
```

`INCLUDE` / `LIB` に ccwrap が入っていない環境では `-DCCWRAP_ROOT=<ccwrap のルート>`
を足す。`-xst -xr -bm` と force-include は `CMakeLists.txt` の Watcom 分岐が付ける。

> 例外モデルは `-xst` を使用のこと。`-xs` `-xss` は watcom c++ のバグを踏む。
> また debug は `-d1` 使用。`-d2` はバグを踏む。

## Watcom 向けの改変

すべて `#ifdef __WATCOMC__` で囲ってあり `#else` 側は upstream のまま。

| ファイル | 何を | なぜ |
| --- | --- | --- |
| `src/build.h` / `src/build.cc` | `SnprintfRate` の配列参照引数をポインタ+サイズに | `char(&)[S]` を推論できない |
| `src/disk_interface.cc` | `::tolower` を `(int(*)(int))` にキャスト | `using namespace std;` があると `<locale>` の 2 引数テンプレート版に負ける |
| `src/test.cc` | `_mktemp_s` を `_mktemp` に | Open Watcom の CRT に `_mktemp_s` が無い |

`CMakeLists.txt` の browse mode は Windows で無効にした。`browse.cc` は
`fork()` / `pipe()` を使うが、Open Watcom は Windows でも `<unistd.h>` を持つので
ヘッダの有無だけでは判定できない。
