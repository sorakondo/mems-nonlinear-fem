---
theme: slidev-theme-swiss
addons:
  - slidev-addon-swiss
themeConfig:
  accent: "#6333CC"
  lang: ja
htmlAttrs:
  lang: ja
layout: cover
title: MEMS共振子の非線形有限要素解析
eyebrow: Research seminar  /  Computational mechanics
subtitle: Sora Kondo
titleSize: 46px
canvasWidth: 1000
fonts:
  provider: none
colorSchema: light
decor: false
transition: none
---

<div class="cover-links">
  <div>
    <div>GitHub<br><a href="https://github.com/sorakondo/mems-nonlinear-fem">https://github.com/sorakondo/mems-nonlinear-fem</a></div>
    <div>スライド<br><a href="https://sorakondo.github.io/mems-nonlinear-fem/">https://sorakondo.github.io/mems-nonlinear-fem/</a></div>
  </div>
  <a class="cover-qr" href="https://sorakondo.github.io/mems-nonlinear-fem/">
    <span style="color: #000">スライド</span>
    <img src="/slides-qr.png" alt="公開スライドを開く QR コード" width="111" height="111">
  </a>
</div>

::title::

MEMS共振子の*非線形*有限要素解析

---
layout: section
no: "01"
eyebrow: Chapter
title: Background
toc: Background　共振周波数の振幅依存性
---

<p class="chapter-topic">共振周波数の振幅依存性</p>

---
eyebrow: Background
---

# MEMS の非線形性と設計課題

| デバイス | 非線形現象 | 設計上の影響 |
|---|---|---|
| [共振子](https://www.kaajakari.net/~ville/research/nonlinear.shtml) | 共振周波数が振幅に依存する | 周波数の安定性が低下する |
| [容量式センサ](https://pmc.ncbi.nlm.nih.gov/articles/PMC6266379/) | 入力加速度と出力の関係が線形性を失う | 線形測定範囲が縮小する |
| [静電アクチュエータ](https://www.falco-systems.com/the_electrostatic_actuation_of_MEMS_with_high_voltage_amplifiers.pdf#page=17) | 電極間隔の減少に伴い静電引力が急増する | プルインが変位を制限する |
| [共振型スキャナ](https://repositum.tuwien.at/handle/20.500.12708/139138) | 大振幅域で周波数応答が変化する | 走査角が目標値から逸脱する |

駆動電圧によって**共振子**のピーク周波数（振幅が最大となる周波数）がどう変わるかを調べる。

---
eyebrow: Background
---

# 駆動電圧と周波数シフト

![Sparselizard full beam — linear and nonlinear frequency responses](/response.png)

---
eyebrow: Background
---

# Duffing 方程式

<div class="duffing">

変位 $x$ に対し、復元力に三次項を加える。

$$
m\ddot x+c\dot x+kx+\textcolor{#6333CC}{\boldsymbol{k_3x^3}}=F\cos\omega t
$$

<div class="duffing-figures">
<figure>
<figcaption>Spring–mass–damper model</figcaption>
<img src="/spring-mass-damper.png" alt="ばね定数 k のばねと減衰係数 c のダンパに接続した質量 m に外力 F(t) が作用し、変位 x(t) が生じる">
</figure>
<figure>
<figcaption>Frequency response</figcaption>
<svg viewBox="0 -16 420 206" role="img" aria-label="駆動周波数に対する変位振幅。線形応答に比べ、軟化型の共振ピークは低周波側、硬化型は高周波側に傾く">
  <path d="M34 33V154H405m-7-4 7 4-7 4M30 40l4-7 4 7" fill="none" stroke="#35313b" stroke-width="1.5" />
  <!-- 共振近傍の一次調和近似。正規化振幅 r = 1/√(1+t²)、離調量 = t + (0, ±82/22) r² -->
  <g fill="none" stroke-width="3" stroke-linecap="round" stroke-linejoin="round">
    <path d="M42.5,139.2 92.3,133.6 120.5,127.9 138.7,122.4 151.5,116.9 161.0,111.5 168.4,106.2 174.3,101.0 179.2,95.9 183.3,91.0 186.8,86.2 189.8,81.5 192.5,77.1 194.9,72.8 197.1,68.7 199.1,64.8 200.9,61.1 202.6,57.6 204.1,54.4 205.6,51.3 207.0,48.6 208.3,46.0 209.6,43.7 210.8,41.7 212.0,39.9 213.1,38.4 214.2,37.2 215.3,36.2 216.4,35.6 217.4,35.1 218.5,35.0 219.6,35.1 220.6,35.6 221.7,36.2 222.8,37.2 223.9,38.4 225.0,39.9 226.2,41.7 227.4,43.7 228.7,46.0 230.0,48.6 231.4,51.3 232.9,54.4 234.4,57.6 236.1,61.1 237.9,64.8 239.9,68.7 242.1,72.8 244.5,77.1 247.2,81.5 250.2,86.2 253.7,91.0 257.8,95.9 262.7,101.0 268.6,106.2 276.0,111.5 285.5,116.9 298.3,122.4 316.5,127.9 344.7,133.6 394.5,139.2" stroke="#77717f" stroke-dasharray="5 5" />
    <path d="M41.2,139.2 89.9,133.6 116.5,127.9 132.9,122.4 143.5,116.9 150.5,111.5 155.1,106.2 158.0,101.0 159.6,95.9 160.3,91.0 160.1,86.2 159.4,81.5 158.3,77.1 156.7,72.8 155.0,68.7 153.0,64.8 150.9,61.1 148.8,57.6 146.7,54.4 144.6,51.3 142.6,48.6 140.8,46.0 139.2,43.7 137.8,41.7 136.6,39.9 135.8,38.4 135.2,37.2 135.0,36.2 135.1,35.6 135.6,35.1 136.5,35.0 137.8,35.1 139.4,35.6 141.4,36.2 143.8,37.2 146.6,38.4 149.7,39.9 153.2,41.7 157.0,43.7 161.2,46.0 165.6,48.6 170.4,51.3 175.4,54.4 180.6,57.6 186.1,61.1 191.8,64.8 197.7,68.7 203.9,72.8 210.2,77.1 216.8,81.5 223.6,86.2 230.7,91.0 238.3,95.9 246.4,101.0 255.4,106.2 265.5,111.5 277.5,116.9 292.5,122.4 312.6,127.9 342.3,133.6 393.2,139.2" stroke="#007b86" />
    <path d="M43.8,139.2 94.7,133.6 124.4,127.9 144.5,122.4 159.5,116.9 171.5,111.5 181.6,106.2 190.6,101.0 198.7,95.9 206.3,91.0 213.4,86.2 220.2,81.5 226.8,77.1 233.1,72.8 239.3,68.7 245.2,64.8 250.9,61.1 256.4,57.6 261.6,54.4 266.6,51.3 271.4,48.6 275.8,46.0 280.0,43.7 283.8,41.7 287.3,39.9 290.4,38.4 293.2,37.2 295.6,36.2 297.6,35.6 299.2,35.1 300.5,35.0 301.4,35.1 301.9,35.6 302.0,36.2 301.8,37.2 301.2,38.4 300.4,39.9 299.2,41.7 297.8,43.7 296.2,46.0 294.4,48.6 292.4,51.3 290.3,54.4 288.2,57.6 286.1,61.1 284.0,64.8 282.0,68.7 280.3,72.8 278.7,77.1 277.6,81.5 276.9,86.2 276.7,91.0 277.4,95.9 279.0,101.0 281.9,106.2 286.5,111.5 293.5,116.9 304.1,122.4 320.5,127.9 347.1,133.6 395.8,139.2" stroke="#6333CC" />
  </g>
  <g text-anchor="middle">
    <text transform="translate(18 94) rotate(-90)" fill="#35313b">Amplitude</text>
    <text x="115" y="0" fill="#007b86" font-weight="bold">Softening<tspan x="115" dy="20">k₃ &lt; 0</tspan></text>
    <text x="219" y="0" fill="#6d6675">Linear<tspan x="219" dy="20">k₃ = 0</tspan></text>
    <text x="323" y="0" fill="#6333CC" font-weight="bold">Hardening<tspan x="323" dy="20">k₃ &gt; 0</tspan></text>
    <text x="219" y="181" fill="#35313b">Drive frequency</text>
  </g>
</svg>
</figure>
</div>

<v-clicks>

- 振幅が増すと、共振曲線は $k_3>0$ で高周波側（硬化）、$k_3<0$ で低周波側（軟化）に傾く。

</v-clicks>

</div>

---
eyebrow: Background
layout: image-left
image: /mode_paraview.png
alt: First out-of-plane mode
frame: false
title: 両持ち梁の振幅とピーク周波数
---

**圧電駆動の両持ち梁**

面外一次曲げモードで梁中央の面外振幅を求める。

**三次元 FEM による評価量**

各層の変形と Si の弾性特性から内力を求め、電圧ごとに定常応答のピーク周波数を特定する。

---
eyebrow: Background
---

# 本セミナーの目的

<div class="objective">

**梁のたわみからピークの移動までを、数式と C++ の対応を追いながら説明する。**

- **解析対象**　圧電駆動両持ち梁の面外一次曲げモード。梁中央の面外振幅を追う。
- **定式化と実装**　全層の幾何学的非線形性と単結晶 Si の材料非線形性を取り入れ、<br>弱形式の各項を [Sparselizard の C++ コード](https://github.com/sorakondo/mems-nonlinear-fem/blob/main/examples/doubly-clamped-beam/src/main.cpp)と対応づける。
- **数値解法**　ハーモニックバランス法（HBM）で定常周期応答を表し、Newton–Raphson 法（NRM）で非線形方程式を解く。

<div class="objective-flow">
<figure>
<svg viewBox="0 0 220 120" role="img" aria-label="Three-dimensional doubly clamped beam with Si, AlN and Au layers">
  <g stroke="#35313b" stroke-width="1" stroke-linejoin="round">
    <!-- 左の固定端 -->
    <path d="M8.8 44.4 20 46V92L8.8 90.4Z" fill="#b8b3bf" />
    <path d="M8.8 44.4 48.8 22.4 60 24 20 46Z" fill="#d6d2dc" />
    <path d="M20 46 60 24V70L20 92Z" fill="#9d97a6" />
    <!-- 梁 -->
    <path d="M20 62 160 82V108L20 88Z" fill="#d9eaf5" />
    <path d="M20 54 160 74V82L20 62Z" fill="#96d6cb" />
    <path d="M20 50 160 70V74L20 54Z" fill="#ffcf72" />
    <path d="M20 50 60 28 200 48 160 70Z" fill="#ffe0a3" />
    <!-- 右の固定端 -->
    <path d="M160 66 171.2 67.6V113.6L160 112Z" fill="#b8b3bf" />
    <path d="M160 66 200 44 211.2 45.6 171.2 67.6Z" fill="#d6d2dc" />
    <path d="M171.2 67.6 211.2 45.6V91.6L171.2 113.6Z" fill="#9d97a6" />
  </g>
</svg>
<figcaption>3D layered beam</figcaption>
</figure>
<span>→</span>
<div class="objective-box">Nonlinear FEM</div>
<span>→</span>
<div class="objective-box">Frequency response<br>at each drive voltage</div>
<span>→</span>
<figure>
<img src="/nonlinear.png" alt="Nonlinear frequency responses with the forced-response peak locus">
<figcaption>Peak shift and peak locus</figcaption>
</figure>
</div>

</div>

---
eyebrow: OUTLINE
layout: toc
title: Outline
---


---
layout: section
no: "02"
eyebrow: Chapter
title: Simulation workflow
toc: Simulation workflow　解析モデルと駆動条件
---

<p class="chapter-topic">解析モデルと駆動条件</p>

---
eyebrow: Simulation workflow
---

# 解析フロー

| 工程 | 処理 | 出力 |
|---|---|---|
| Gmsh | 形状定義・メッシュ生成 | 有限要素メッシュ |
| Sparselizard | 物性・境界条件の設定と線形・非線形解析 | 変位・電位 |
| ParaView | モード形状と軸ひずみの可視化 | 一次曲げモード・軸ひずみ分布 |
| Python | 共振周波数/振幅の抽出 | 周波数応答曲線 |

**周波数応答**　励振周波数と梁中央の面外変位の基本波振幅 $A_z$ の関係

---
eyebrow: Simulation workflow
layout: image-left
image: /beam.png
alt: Clamped beam and electrode interfaces
frame: false
ratio: "3:2"
title: 梁の固定条件と交流駆動
---


| 層 | 役割 | 厚さ |
|---|---|---:|
| Au | 上部電極 | 0.1 µm |
| AlN | 圧電層 | 0.5 µm |
| Si | 基板 | 2.0 µm |

AlN 層の面内伸縮で梁が曲がる。

---
layout: section
no: "03"
eyebrow: Chapter
title: Linear FEM
toc: Linear FEM　圧電連成と線形応答
---

<p class="chapter-topic">圧電連成と線形応答</p>

---
eyebrow: Linear FEM
layout: two-cols
align: center
title: 圧電行列と電気機械連成
---

**機械系**　変位勾配から微小ひずみを求める。

$$
\varepsilon=\tfrac12(\nabla u+\nabla u^T)
$$

AlN の応力には電界も寄与する。

$$
\sigma=H\varepsilon-\textcolor{#6333CC}{\boldsymbol{C_p}}\,\mathcal E
$$

::right::

**電気系**　電位勾配から電界を求める。

$$
\mathcal E=-\nabla v
$$

電気変位にはひずみも寄与する。

$$
D=\textcolor{#6333CC}{\boldsymbol{C_p^T}}\,\varepsilon+\kappa\mathcal E
$$

---
eyebrow: Linear FEM
---

# 弱形式の導出

| | 梁全体 $\Omega$ | 圧電層 $\Omega_p$ |
|---|---|---|
| 支配方程式 | $\rho\ddot u=\nabla\cdot(\sigma+\sigma_d)$ | $\nabla\cdot D=0$ |
| 試験関数 | 固定端で $\delta u=0$ | 電極上で $\delta v=0$ |
| 自然境界条件 | 自由表面で表面力が零 | 絶縁面で $D\cdot n=0$ |

$$
\begin{aligned}
-\int_\Omega \rho\ddot u\cdot\delta u\,dV
-\int_\Omega(\sigma+\sigma_d)\cdot\varepsilon(\delta u)\,dV&=0\\
\int_{\Omega_p}D\cdot\nabla\delta v\,dV&=0
\end{aligned}
$$

$\sigma_d=\beta H\dot\varepsilon$ は剛性比例減衰による応力。

---
eyebrow: Linear FEM
clicks: 4
---

# 線形解析コードの全体構成

<div class="code-overview">
<div class="code-overview-physics">
<div :class="{ on: $clicks === 0 }">

**A1　場と境界条件**

両端で $u=0$。上面 $v=V_{\rm ac}\cos\omega t$、下面 $v=0$

</div>
<div :class="{ on: $clicks === 1 }">

**A2　構成則と材料定数**

$\sigma=H\varepsilon-C_p\mathcal E$<br>
$D=C_p^T\varepsilon+\kappa\mathcal E$

</div>
<div :class="{ on: $clicks === 2 }">

**B　短絡固有値解析**

$K\phi=\lambda M\phi$

</div>
<div :class="{ on: $clicks === 3 }">

**C　弱形式**

$-\int_\Omega\rho\ddot u\cdot\delta u-\int_\Omega(\sigma+\sigma_d)\cdot\varepsilon(\delta u)=0$<br>
$\int_{\Omega_p}D\cdot\nabla\delta v=0$

</div>
<div :class="{ on: $clicks >= 4 }">

**D　線形応答**

$A_{\rm lin}(f)x=b(V_{\rm ac})$

</div>
</div>

```cpp {1-6|7-14|15-18|19-27|28-31}
// A1  メッシュ・未知場・境界条件
mesh mymesh("beam.msh");
field u("h1xyz",{1,2,3,4,5}), v("h1",{1,2,3,4,5});
u.setconstraint(clamp);
v.setconstraint(ground, 0);
v.setport(plus, Vp, Qp);
// A2  材料定数の設定と弾性行列の構築
parameter rho; rho|au = 19300; rho|aln = 3255; rho|si = 2330;
expression Kaln(3,3,{9.5, 9.5, 9.5}); Kaln = Kaln * eps0;
expression Caln(6,3,{0,0,-0.58, 0,0,-0.58, 0,0,1.55, /* … */});
expression Hau(6,6,{201.6417e9, 169.6747e9, 169.6747e9, 0, 0, 0, /* … */});
expression Haln(6,6,{410.5e9, 148.5e9, 98.9e9, 0, 0, 0, /* … */});
const double c11=silicon.values.at(0), c12=silicon.values.at(1), c44=silicon.values.at(2);
expression Hsi(6,6,{c11,c12,c12,0,0,0, /* … */ 0,0,0,0,0,c44});
// B  短絡固有値解析
modes.generate();
eigenvalue eig(modes.K(),modes.M());
eig.compute(4,0.0);
// C  駆動電圧と周波数の掃引・弱形式
for (double Pin : drivePowers) {
    double Vin=std::sqrt(Pin*Zref);
    for (int k=first;k<=lastIndex;k++) {
        double fd=f0*(1+k/(4*Q));
        setfundamentalfrequency(fd);
        formulation piezo;
        piezo += Vp.harmonic(3) - Vin; // cos(wt) component
        piezo += integral(si,   predefinedelasticity(dof(u), tf(u), Hsi),   0, 1);
        // D  線形応答の求解と記録
        piezo.generate({0,1});
        vec x=solve(piezo.A(),piezo.b());
        record(x,"linear",true,1,0,0);
    }
}
```

</div>

---
eyebrow: Linear FEM  /  A1  Boundary conditions
layout: image-left
image: /beam.png
alt: Clamps and midpoint
frame: false
title: 変位の拘束
---

**固定端**　両端面で $u=\mathbf 0$

```cpp {1-3|4|all}
mesh mymesh("beam.msh");
int mecadomain =
    selectunion({au, aln, si});
u.setconstraint(clamp);
```

---
eyebrow: Linear FEM  /  A1  Boundary conditions
layout: image-left
image: /beam.png
alt: Clamps and midpoint
frame: false
title: AlN 層の電位境界条件
---

**上面**　$v=V_{\rm ac}\cos\omega t$<br>
**下面**　$v=0$

```cpp {1-2|3-4|5|all}
u.setorder(mecadomain, 2);
v.setorder(elecdomain, 2);
v.setconstraint(ground, 0);
v.setport(plus, Vp, Qp);
piezo += Vp.harmonic(3) - Vin;
```

変位は全層、電位は AlN 層で二次補間する。ID 3 は基本波の余弦成分。

---
eyebrow: Linear FEM  /  A2  Materials
layout: two-cols
align: center
title: 各層の応力計算
---

| 層 | 密度 [kg/m³] | 弾性行列 |
|---|---:|---|
| Si | 2,330 | `Hsi` |
| AlN | 3,255 | `Haln` |
| Au | 19,300 | `Hau` |

$\sigma_{\rm elastic}=H\varepsilon$ には工学せん断ひずみを用いる。

::right::

**単結晶 Si**　独立な定数は 3 個

```cpp {2-4|5-7|all}
expression Hsi(6,6, {
    c11, c12, c12, 0,   0,   0,
    c12, c11, c12, 0,   0,   0,
    c12, c12, c11, 0,   0,   0,
    0,   0,   0,   c44, 0,   0,
    0,   0,   0,   0,   c44, 0,
    0,   0,   0,   0,   0,   c44
});
```

---
eyebrow: Linear FEM  /  C  Mechanical balance
---

# 運動方程式の弱形式と 4 項

$$
\begin{aligned}
-\int_\Omega\rho\ddot u\cdot\delta u\,dV
-\int_\Omega H\varepsilon(u)\cdot\varepsilon(\delta u)\,dV&\\
-\int_\Omega\beta H\varepsilon(\dot u)\cdot\varepsilon(\delta u)\,dV
-\textcolor{#6333CC}{\boldsymbol{\int_{\Omega_p}C_p\nabla v\cdot\varepsilon(\delta u)\,dV}}&=0
\end{aligned}
$$

| 弱形式の項（左辺の順） | `integral` 内のコード |
|---|---|
| 慣性項　$-\rho\ddot u\cdot\delta u$ | `-rho*dtdt(dof(u))*tf(u)` |
| 弾性項　$-H\varepsilon(u)\cdot\varepsilon(\delta u)$ | `predefinedelasticity(dof(u), tf(u), Haln)` |
| 減衰項　$-\beta H\varepsilon(\dot u)\cdot\varepsilon(\delta u)$ | `beta*predefinedelasticity(dt(dof(u)), tf(u), Haln)` |
| **圧電連成項**　$-C_p\nabla v\cdot\varepsilon(\delta u)$ | `-(Caln*grad(dof(v)))*strain(tf(u))` |

試験関数 $\delta u$ は `tf(u)`。弾性項と減衰項は AlN の例で、負号は `predefinedelasticity` に含まれる。

---
eyebrow: Linear FEM  /  C  Electric balance
---

# Gauss の法則の弱形式と 2 項

$$
-\int_{\Omega_p}(\kappa\nabla v)\cdot\nabla\delta v\,dV
+\textcolor{#6333CC}{\boldsymbol{\int_{\Omega_p}(C_p^T\varepsilon(u))\cdot\nabla\delta v\,dV}}=0
$$

| 弱形式の項（左辺の順） | `integral` 内のコード |
|---|---|
| 誘電項　$-(\kappa\nabla v)\cdot\nabla\delta v$ | `-(Kaln*grad(dof(v)))*grad(tf(v))` |
| **圧電連成項**　$+(C_p^T\varepsilon)\cdot\nabla\delta v$ | `+(transpose(Caln)*strain(dof(u)))*grad(tf(v))` |

試験関数 $\delta v$ は `tf(v)`。圧電行列は機械系の $C_p$ の転置 $C_p^T$ となる。

両項を機械系と共通の `piezo` に加え、変位と電位を同時に解く。

---
eyebrow: Linear FEM  /  D  Frequency response
layout: image-left
image: /linear.png
alt: Sparselizard full beam — linear response
frame: false
title: 線形解析結果
---

$$
A_{\rm lin}(f)x=b(V_{\rm ac})
$$

```cpp
piezo.generate({0,1});
vec x=solve(piezo.A(),piezo.b());
```

駆動電圧が 50 → 100 mV と倍増すると、ピーク振幅も **5.85 → 11.70 nm** と倍増した。

約 155 Hz 間隔の 33 点で掃引した結果、全 6 条件でピークは短絡時の一次曲げ固有振動数 **12.402009 MHz** の点に現れた。

---
layout: section
no: "04"
eyebrow: Chapter
title: Nonlinear FEM
toc: Nonlinear FEM　有限変形と Si の高次弾性
---

<p class="chapter-topic">有限変形と Si の高次弾性</p>

---
eyebrow: Nonlinear FEM
---

# 非線形性の要因

<div class="nl-factors">
<div>

## 幾何学的非線形性

**変位 → ひずみ**（全層）

$$
E=\tfrac12(G+G^T)+\textcolor{#6333CC}{\boldsymbol{\tfrac12 G^TG}},\quad G=\nabla_X u
$$

大きくたわむと梁が軸方向に伸び、**変位の二次項**が無視できなくなる。

</div>
<div v-click>

## 材料非線形性

**ひずみ → 応力**（単結晶 Si）

$$
S_1=c_{11}E_1+\textcolor{#6333CC}{\boldsymbol{\tfrac12c_{111}E_1^2+\tfrac16c_{1111}E_1^3}}
$$

応力がひずみに比例せず、**接線弾性係数**がひずみで変化する（式は単軸ひずみの例）。

</div>
</div>

---
eyebrow: Nonlinear FEM
clicks: 3
---

# 線形解析コードに追加する 3 か所

<div class="code-extend">
<div class="code-extend-steps">
<div class="base">

**A1・A2・B**　線形解析と共通

</div>
<div :class="{ on: $clicks === 0 || $clicks === 1 }">

**＋E　ひずみと応力**

有限ひずみ、応力、材料接線を定義

</div>
<div :class="{ on: $clicks === 0 || $clicks === 2 }">

**＋C　弱形式の非線形項**

反復では線形項 `1` の代わりに非線形項 `2` を使う

</div>
<div :class="{ on: $clicks === 0 || $clicks === 3 }">

**＋F　Newton 反復**

線形解 D を初期値にして、収束まで解き直す

</div>
</div>

```cpp {3-6,10-11,15-21|3-6|10-11|15-21}
// A1・A2  場、境界条件、材料定数
// B  短絡固有値解析
// E  有限ひずみ、応力、材料接線
expression E=greenlagrangestrain(u);
auto law=material(E,Hsi,highOrder);
expression offset=law.stress-law.tangent*E;
// C  弱形式（Si の弾性項の例）
piezo += integral(mecadomain, -rho*dtdt(dof(u))*tf(u), 0, 0);
piezo += integral(si, predefinedelasticity(dof(u), tf(u), Hsi), 0, 1);
piezo += integral(si, nHB,
    predefinedelasticity(dof(u), tf(u), u, law.tangent, offset), 0, 2);
// D  線形解
piezo.generate({0,1});
vec x=solve(piezo.A(),piezo.b());
// F  Newton 反復
setFields(x);
while (it<maxiter) {
    piezo.generate({0,2});
    // … 求解、収束判定、緩和更新
    setFields(x);
}
```

</div>

---
eyebrow: Nonlinear FEM
---

# たわみによる軸ひずみ

変位勾配を $G=\nabla_X u$ とすると、Green–Lagrange ひずみは

$$
E=\underbrace{\tfrac12(G+G^T)}_{\varepsilon}+\textcolor{#6333CC}{\boldsymbol{\tfrac12 G^TG}}
$$

梁軸を $X$、面外方向を $z$ とすると、軸ひずみにはたわみ勾配の二乗が現れる。

$$
E_{XX}=u_{x,X}+\tfrac12\left(u_{x,X}^2+u_{y,X}^2+\textcolor{#6333CC}{\boldsymbol{u_{z,X}^2}}\right)
$$

```cpp {1|2-3|all}
expression E=greenlagrangestrain(u);
// … greenlagrangestrain 内の第 1 成分
dxcompxu + 0.5*(pow(dxcompxu,2) + pow(dxcompyu,2) + pow(dxcompzu,2)),
```

---
eyebrow: Nonlinear FEM
---

# 有限変形と圧電連成

圧電行列 $C_p$ は一定、試験関数の勾配は $T=\nabla_X\delta u$ とする。

| AlN の連成項 | 微小変形 | 有限変形 |
|---|---|---|
| 機械系 | $-(C_p\nabla v)\cdot\delta\varepsilon$ | $-(C_p\nabla v)\cdot\textcolor{#6333CC}{\boldsymbol{\delta E}}$ |
| 電気系 | $(C_p^T\varepsilon)\cdot\nabla\delta v$ | $(C_p^T \textcolor{#6333CC}{\boldsymbol{E}})\cdot\nabla\delta v$ |

$$
\delta E=\mathrm{sym}(T+G^TT),\qquad E=\mathrm{sym}(G)+\tfrac12 G^TG
$$

**仮想ひずみ $\delta E$** と **現在のひずみ $E$** はともに変位に依存する。

---
eyebrow: Nonlinear FEM
layout: two-cols
align: center
ratio: "2:3"
title: 仮想ひずみと現在のひずみ
---

**機械系**

`variation(g,t)` で試験関数の方向に $E$ を微分する。

**電気系**

`greenlagrangestrain(g)` で現在の $E$ を評価する。

::right::

```cpp {1-2|4-5|7-8|all}
// variation(g,t) の内部
return strain(dw+transpose(g)*dw);

// piezoMechanical の第 1 項
-(C*grad(dof(v)))*variation(g,t)

// piezoElectrical の現在ひずみによる項
(transpose(C)*greenlagrangestrain(g))*grad(tf(v))
```

Newton 法の増分項は省略。`C` は AlN の圧電行列 `Caln`。

---
eyebrow: Nonlinear FEM
---

# Si の高次弾性定数

25 °C、自由電子濃度 0 ではキャリア補正は零だが、母材の高次弾性項は残る。

| 弾性定数 | 配列の添字 | 軸方向成分 | 用途 |
|---|---|---|---|
| 2 次 | 0–2 | $c_{11}$ | `Hsi` の構築 |
| 3 次 | 3–8 | $c_{111}=-795$ GPa | 応力の二次項 |
| 4 次 | 9–19 | $c_{1111}=612.74$ GPa | 応力の三次項 |

```cpp {1-2|3|all}
for (std::size_t i=3;i<silicon.values.size();++i)
    highOrder.emplace_back(silicon.names[i].substr(1),silicon.values[i]);
auto law=material(E,Hsi,highOrder);
```

---
eyebrow: Nonlinear FEM
layout: image-left
image: /material_tangent.png
alt: Silicon stress and tangent under uniaxial strain
frame: false
title: 接線弾性係数のひずみ依存性
---

$E_1=E_{XX}$ のみが非零の場合、第 2 Piola–Kirchhoff 応力の軸成分は

$$
S_1=c_{11}E_1+\tfrac12 c_{111}E_1^2+\tfrac16 c_{1111}E_1^3
$$

**材料接線**は応力–ひずみ曲線の接線の傾き。

$$
\frac{dS_1}{dE_1}=c_{11}+c_{111}E_1+\tfrac12c_{1111}E_1^2
$$

図のひずみ 3.5% は接線を示すための例。

---
eyebrow: Nonlinear FEM
---

# 高次弾性が応力と材料接線に及ぼす影響

`material` は定数の添字数 $r$ から接線への寄与 `term` を先に求める。

```cpp {1-2|3|4|all}
expression term = c*E.at(ij[2],0);
if (ij.size()==4) term = 0.5*term*E.at(ij[3],0);
H[k] = H[k]+term;
S[i] = S[i]+(1.0/(ij.size()-1))*term*E.at(j,0);
```

| 単軸ひずみの例 | 接線に加える項 | 応力に加える項 |
|---|---|---|
| $r=3$ | $c_{111}E_1$ | $c_{111}E_1^2/2$ |
| $r=4$ | $c_{1111}E_1^2/2$ | $c_{1111}E_1^3/6$ |

接線に $H_{\rm Si}$、応力に $H_{\rm Si}E$ を加える。

---
eyebrow: Nonlinear FEM
layout: image-left
image: /material_tangent.png
alt: Tangent and stress offset
frame: false
title: 接線の切片から応力を復元
---

ひずみ $E$ での接線 $H_T=\partial S/\partial E$ で応力を一次近似する。

$$
S_{\rm tan}(E')=H_TE'+\underbrace{(S-H_TE)}_{\rm offset}
$$

```cpp
expression offset=law.stress-law.tangent*E;
```

切片で補正すると、$E'=E$ で近似応力が元の応力 $S$ と一致する。

---
eyebrow: Nonlinear FEM
layout: two-cols
align: center
ratio: "2:3"
title: 線形版の弾性項の符号と実装
---

**応力と仮想ひずみの内積**

$$
-(H\varepsilon(u))\cdot\varepsilon(\delta u)
$$

`dof(u)` は未知変位、`tf(u)` は試験関数。

::right::

**呼び出し側**　AlN の弾性行列を渡す。

```cpp
predefinedelasticity(dof(u), tf(u), Haln)
```

**[Sparselizard の線形弾性項](https://github.com/halbux/sparselizard/blob/e536ff15905556400909b47c4ff3df405e288b44/src/expression/operation/sl.cpp#L2745-L2752)**

```cpp
return -( H*strain(dofu) ) * strain(tfu);
```

`strain` の $xy$ 成分は工学せん断ひずみ $u_{x,y}+u_{y,x}$。

---
eyebrow: Nonlinear FEM
---

# 剛性行列と残差の計算

```cpp {1|3-4|5|all}
predefinedelasticity(dof(u), tf(u), u, law.tangent, offset)
// … Sparselizard の有限変形分岐
expression Ei = greenlagrangestrain(gradu);
expression Si = H*Ei;
return -(H*ei)*deltae - (Si+prestress)*deltaeta - (Si+prestress)*deltae;
```

| [関数内の式](https://github.com/halbux/sparselizard/blob/e536ff15905556400909b47c4ff3df405e288b44/src/expression/operation/sl.cpp#L2870-L2917) | 役割 |
|---|---|
| `-(H*ei)*deltae` | 材料剛性（材料接線から求めた応力増分） |
| `-(Si+prestress)*deltaeta` | 幾何剛性（現在の応力と仮想ひずみの変化の積） |
| `-(Si+prestress)*deltae` | 残差（現在の応力による内力） |

---
layout: section
no: "05"
eyebrow: Chapter
title: Periodic response
toc: Periodic response　ハーモニックバランス法と Newton 法
---

<p class="chapter-topic">ハーモニックバランス法と Newton 法</p>

---
eyebrow: Periodic response
---

# 離散化した運動方程式と周期解

未知量は時間変化する節点変位 $u_h$ と節点電位 $v_h$。

$$
\begin{aligned}
M\ddot u_h+C_d\dot u_h+f_{\rm int}(u_h,v_h)&=f_{\rm ext}(t)\\
r_{\rm elec}(u_h,v_h,t)&=0
\end{aligned}
$$

駆動電圧は電極の境界条件で与え、非線形復元力は $f_{\rm int}$ に含める。

1. **ハーモニックバランス法**で周期波形を有限個の調波係数 $x$ で表す。
2. **Newton 法**で各周波数の非線形方程式 $R(x;f_d)=0$ を解く。

---
eyebrow: Periodic response
layout: image-left
image: /harmonics.png
alt: Illustrative harmonic decomposition
frame: false
title: ハーモニックバランス法による定常応答解析
---

$Q=20\,000$ では過渡振動が長く続く。周期解を仮定し、各基底への残差の射影を零にする。

$$
u(t)\approx u_0+\sum_{j=1}^2(s_j\sin j\omega t+c_j\cos j\omega t)
$$

基本波同士の積から直流成分と第 2 高調波が生じる。

$$
\cos^2\omega t=\tfrac12(1+\cos 2\omega t)
$$

---
eyebrow: Periodic response
---

# 基本波の振幅と位相

| 調波 ID | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| 基底 | $1$ | $\sin\omega t$ | $\cos\omega t$ | $\sin2\omega t$ | $\cos2\omega t$ |
| 電圧係数 | 0 | 0 | $V_{\rm ac}$ | 0 | 0 |

$$
A_z=\sqrt{c_1^2+s_1^2},\qquad \phi=\operatorname{atan2}(-s_1,c_1)
$$

```cpp {1|2|all}
double c=component(3), s=component(2);
csv << "," << std::hypot(c,s) << "," << std::atan2(-s,c);
```

$A_z\cos(\omega t+\phi)$ の正弦係数は $s_1=-A_z\sin\phi$。

---
eyebrow: Periodic response
layout: image-left
image: /newton.png
alt: Newton step for a scalar residual
frame: false
title: Newton 法の更新式
---

1 自由度での接線と横軸の交点は $x^*=x-R(x)/R'(x)$。

連成系では $J=\partial R/\partial x$ として

$$
\underbrace{J}_{A}x^*=\underbrace{Jx-R(x)}_{b}
$$

```cpp {1-3|4|all}
piezo.generate({0,2});
mat A=piezo.A();
vec b=piezo.b();
vec next=solve(A,b);
```

---
eyebrow: Periodic response
layout: two-cols
align: center
ratio: "2:3"
title: 圧電連成項の線形化
---

**機械系**

$\Delta G=\nabla_X(u^*-u)$ による仮想ひずみの変化は $\mathrm{sym}(\Delta G^T T)$。

**電気系**

現在のひずみ $E$ に $\mathrm{sym}(\Delta G+G^T\Delta G)$ を加算する。

::right::

```cpp {1-3|5-8|all}
// piezoMechanical
return -(C*grad(dof(v)))*variation(g,t)
       -stress*strain(transpose(grad(dof(u))-g)*t);

// piezoElectrical
return (transpose(C)*(greenlagrangestrain(g)
        +variation(g,grad(dof(u))-g)))
        *grad(tf(v));
```

`grad(dof(u))-g` が $\Delta G$ に対応する。

---
eyebrow: Periodic response
layout: two-cols
align: center
ratio: "2:3"
title: 更新量と残差による収束判定
---

**相対更新量**

$$
\frac{\|x^*-x\|_\infty}{\|x\|_\infty}<10^{-3}
$$

**相対残差**

$$
\frac{\|b-Ax\|_2}{\|b\|_2}<10^{-6}
$$

現在の残差は $b-Ax=-R(x)$ から求める。

::right::

```cpp {1-2|3-7|all}
change=(next-x).norm("infinity")/x.norm("infinity");
residual=(b-A*x).norm()/b.norm();
if (change<relres_tol && residual<residual_tol) {
    previous=x;
    usePrevious=true;
    break;
}
```

両基準を満たせば、**更新前の $x$** を収束解とする。

---
eyebrow: Periodic response
---

# 更新幅の調整と接線行列の再構築

$$
x\leftarrow(1-\lambda)x+\lambda x^*,\qquad 0.05\leq\lambda\leq0.8
$$

```cpp {1-3|4-5|all}
relaxation=std::clamp(
    relaxation*(change>last ? 0.5 : 1.1),0.05,0.8);
last=change;
x=(1-relaxation)*x+relaxation*next;
setFields(x);
```

- 緩和係数は 0.7 から開始。更新量が増えたら 0.5 倍、それ以外は 1.1 倍する。
- 変位と電位を更新し、接線行列を組み直す。**200 回**で収束しなければ未収束と記録する。

---
layout: section
no: "06"
eyebrow: Chapter
title: Frequency sweep
toc: Frequency sweep　強制応答のピーク比較
---

<p class="chapter-topic">強制応答のピーク比較</p>

---
eyebrow: Frequency sweep
---

# 駆動条件と掃引範囲

| 項目 | 設定 |
|---|---|
| 駆動電圧振幅 $V_{\rm ac}$ | 50、100、150、200、300、500 mV |
| 中心周波数 $f_0$ | 12.402009 MHz（短絡時の面外一次曲げ） |
| 計算点 | 各電圧 33 周波数、合計 198 点 |

$$
f_d=f_0\left(1+\frac{k}{4Q}\right),\qquad k=-16,\ldots,16,\quad Q=20\,000
$$

隣り合う点の間隔は $f_0/(4Q)\approx155$ Hz。周波数の低い順に掃引し、直前の収束解を次の初期値にする。

---
eyebrow: Frequency sweep
clicks: 2
---

# 収束しない点は線形解から再計算

<div class="code-extend">
<div class="code-extend-steps">
<div :class="{ on: $clicks === 0 }">

**1　初期値を選ぶ**

直前の収束解があれば使い、なければ線形解から始める

</div>
<div :class="{ on: $clicks === 1 }">

**2　収束の成否を記録**

失敗したら `usePrevious` は `false` のままで、次の周波数は線形解から始まる

</div>
<div :class="{ on: $clicks >= 2 }">

**3　失敗した点を再計算**

Python から `BEAM_K` で 1 点だけ実行する。直前の解がないので線形解から始まる

</div>
<div class="base">

**結果**　500 mV、12.403714 MHz の 1 点を再計算し、全 198 点が収束

</div>
</div>
<div class="retry-code">

```cpp {1-2|3,7-10|none}{at:1}
vec x=solve(piezo.A(),piezo.b());   // 線形解
if (usePrevious) x=previous;        // 直前の収束解
usePrevious=false;
// … 緩和係数などの準備
while (it<maxiter) {
    // … Newton 反復
    if (change<relres_tol && residual<residual_tol) {
        previous=x;
        usePrevious=true;
        break;
    }
}
```

```python {none|none|4-6}{at:1}
for row in rows:
    if row["converged"] == "1":
        continue
    env = dict(os.environ, BEAM_MV=str(voltage), BEAM_K=str(index))
    subprocess.run([executable, "sweep", "25", "0"], env=env)
    row.update(result, retry=1)
```

</div>
</div>

---
eyebrow: Frequency sweep
---

# 非線形応答のピーク比較

<div class="sweep-results">

![Nonlinear frequency responses with the peak locus](/nonlinear.png)

<div>

| 電圧<br>[mV] | 線形振幅<br>[nm] | 非線形振幅<br>[nm] | 非線形ピーク<br>[MHz] | 50 mV との差<br>[Hz] |
|---:|---:|---:|---:|---:|
| 50 | 5.85 | 5.84 | 12.402009 | 0 |
| 100 | 11.70 | 11.46 | 12.402009 | 0 |
| 150 | 17.55 | 17.54 | 12.402164 | 155 |
| 200 | 23.40 | 23.01 | 12.402319 | 310 |
| 300 | 35.10 | 34.79 | 12.402629 | 620 |
| 500 | 58.50 | 57.78 | 12.403559 | 1,550 |

線形ピークは全条件で 12.402009 MHz。非線形ピークは高電圧ほど高周波側へ移る。ひし形は再計算した点。

</div>
</div>

---
eyebrow: Frequency sweep
layout: image-left
image: /shift.png
alt: Sparselizard full beam — shift relative to 50 mV
frame: false
ratio: "3:2"
title: ピーク周波数が約 1.55 kHz 上昇
---

**低電圧の 2 条件**

ピークは同じ掃引点に現れた。155 Hz 未満の差を見分けるには、掃引間隔を狭める必要がある。

**最大電圧**

最低電圧時に比べ、振幅は 5.84 → 57.78 nm に増加し、ピーク周波数は 1,550 Hz（掃引間隔の 10 倍）上昇した。

---
layout: section
no: "07"
eyebrow: Chapter
title: Summary
toc: Summary　結論と検証課題
---

<p class="chapter-topic">結論と検証課題</p>

---
eyebrow: Summary
---

# 全梁モデルで見られた硬化傾向

| | 線形 FEM | 非線形 FEM |
|---|---|---|
| ひずみ | $\mathrm{sym}(G)$ | 全層で $G^TG/2$ を追加 |
| Si の弾性 | 一定の $H_{\rm Si}$ | 応力 $S(E)$ と材料接線 $H_T$ |
| 周期応答 | 調波係数を直接求解 | Newton 法で反復求解 |
| ピーク周波数 | 12.402009 MHz で一定 | 12.402009 → 12.403559 MHz |

駆動電圧を **50 mV から 500 mV** に上げると、非線形応答のピークは **約 1.55 kHz** 高周波側へ移動した。ピークは約 155 Hz 間隔の掃引点から抽出した。

今後はピーク近傍を再掃引し、分枝の安定性を調べる。

---
layout: section
no: "A"
eyebrow: Appendix
title: Appendix
---

<p class="chapter-topic">補足資料</p>

---
eyebrow: Appendix A  /  Weak form
---

# 境界積分が零となる条件

全応力を $\Sigma=\sigma+\sigma_d$ とおき、発散定理で体積積分と境界積分に分ける。

$$
\int_\Omega(\nabla\cdot\Sigma)\cdot\delta u\,dV
=\int_{\partial\Omega}(\Sigma n)\cdot\delta u\,dA
-\int_\Omega\Sigma:\nabla\delta u\,dV
$$

固定端で $\delta u=0$、自由表面で $\Sigma n=0$ のため、境界項は零。

$$
\int_{\Omega_p}(\nabla\cdot D)\delta v\,dV
=\int_{\partial\Omega_p}(D\cdot n)\delta v\,dA-\int_{\Omega_p}D\cdot\nabla\delta v\,dV
$$

電極で $\delta v=0$、絶縁面で $D\cdot n=0$。

---
eyebrow: Appendix B  /  Silicon
---

# Si の弾性定数のキャリア補正

ひずみが伝導帯の各谷のエネルギーを変え、谷間の電子の再分布が弾性定数に影響する。

$$
C^{(r)}(T,n)=C_{\rm host}^{(r)}(T)+\Delta C^{(r)}(T,n),\qquad r=2,3,4
$$

- 母材の 2 次定数は温度に依存し、3 次・4 次定数は一定とする。
- 電子濃度と温度は空間的に一様で、谷間の平衡化は振動周期より速いと仮定する。
- 今回は $n=0$ のため、母材のみが寄与する。

[キャリア補正の導出 ／ Moskovtsev & Dykman](https://arxiv.org/abs/1611.09912)

---
eyebrow: Appendix C  /  Tangent verification
---

# 中心差分による材料接線の検証

`checkMaterial()` にはせん断を含む混合ひずみと試験用の係数を使う。

$$
(H_T)_{ij}\approx\frac{S_i(E+h e_j)-S_i(E-h e_j)}{2h},\qquad h=10^{-5}
$$

```cpp
auto ep=e, em=e;
ep[j]=e[j]+h;
em[j]=e[j]-h;
auto plus=law(ep), minus=law(em);
```

各方向 $j$ で応力 6 成分を差分し、解析接線との絶対差が $10^{-7}$ 未満か確認する。

---
eyebrow: Appendix D  /  Validation
---

# 掃引点の収束とピーク推定の精度

| 検証項目 | 確認方法 |
|---|---|
| ピーク位置の精度 | 欠測・掃引端での最大値を確認し、内部の最大点付近を細かく掃引 |
| メッシュ依存性 | メッシュを細分化し、中央振幅とピーク位置を比較 |
| 高調波の打切り次数 | 調波数を増やし、中央振幅とピーク位置を比較 |
| 履歴依存性・不安定分枝 | 逆方向の掃引、分枝追跡、動的安定性解析 |

**全 198 点で収束**し、**全 6 条件でピークが掃引範囲の内側**にあった。

---
eyebrow: Appendix E  /  Eigenmodes
layout: image-left
image: /mode_section.png
alt: First bending mode and normalized axial strain
frame: false
title: 短絡時の面外一次曲げモード
---

$$
K\phi_i=\lambda_i M\phi_i,\quad f_i=\sqrt{\lambda_i}/(2\pi)
$$

```cpp
eigenvalue eig(modes.K(),modes.M());
eig.compute(4,0.0);
```

$\lambda_i>0$ かつ中央の面外変位の絶対値が最大変位ノルムの半分以上となるモードから、最低周波数を選ぶ。

六面体要素 72 個での固有振動数は **12.402009 MHz**。
