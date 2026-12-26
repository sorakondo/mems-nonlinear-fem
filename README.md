# MEMS共振子の非線形有限要素解析

圧電駆動の両持ち梁（Si / AlN / Au）を対象に、駆動電圧による共振ピーク周波数の変化を三次元有限要素法で解析します。全層の幾何学的非線形性と単結晶 Si の高次弾性を取り入れ、ハーモニックバランス法と Newton 法で周期応答を求めます。実装には [Sparselizard](https://github.com/halbux/sparselizard) を使います。

## 発表資料

| | 日本語 | English |
|---|---|---|
| Web | [スライドを開く](https://sorakondo.github.io/mems-nonlinear-fem/) | [Open slides](https://sorakondo.github.io/mems-nonlinear-fem/en/) |
| PDF | [seminar-ja.pdf](slides/seminar-ja.pdf) | [seminar-en.pdf](slides/seminar-en.pdf) |

## 構成

| パス | 内容 |
|---|---|
| `slides/` | 発表資料（PDF） |
| `slidev/` | Web 版スライドのソース（`pnpm install` の後、`pnpm dev` で表示） |
| `examples/doubly-clamped-beam/src/` | 解析コード（C++） |
| `examples/doubly-clamped-beam/beam.geo`, `beam.msh` | 形状定義とメッシュ |
| `examples/doubly-clamped-beam/scripts/` | 掃引の実行と作図 |
| `flake.nix`, `nix/` | 開発環境と Sparselizard のビルド設定 |

## 実行方法

[Nix](https://nixos.org/)（flakes を有効化、x86_64-linux）を使います。

```bash
nix develop
cd examples/doubly-clamped-beam
cmake -S . -B build -DCMAKE_PREFIX_PATH="$MEMS_SPARSELIZARD_STORE"
cmake --build build
ctest --test-dir build
```

線形応答のみを計算する場合（温度 25 °C、電子濃度 0）:

```bash
OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1 ./build/beam linear 25 0
```

発表資料の全条件（6 電圧 × 33 周波数）を計算して作図する場合:

```bash
bash scripts/run_voltage_sweep.sh
python3 scripts/plot_full_beam.py output/seminar-mV.csv output/figures
```

結果は `output/` に出力されます。

## シリコンの弾性定数の出典

- 2次（温度依存の式）: Y. P. Varshni, [Phys. Rev. B 2, 3952 (1970)](https://doi.org/10.1103/PhysRevB.2.3952)
- 3次: J. J. Hall, [Phys. Rev. 161, 756 (1967)](https://doi.org/10.1103/PhysRev.161.756)
- 4次: H. Chen et al., [npj Comput. Mater. 6, 115 (2020)](https://doi.org/10.1038/s41524-020-00382-8)
- キャリア補正: K. Moskovtsev, M. I. Dykman, [Phys. Rev. B 95, 085426 (2017)](https://doi.org/10.1103/PhysRevB.95.085426)
