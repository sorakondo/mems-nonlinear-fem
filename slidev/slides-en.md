---
theme: slidev-theme-swiss
addons:
  - slidev-addon-swiss
themeConfig:
  accent: "#6333CC"
  lang: en
htmlAttrs:
  lang: en
routerMode: hash
layout: cover
title: Nonlinear Finite Element Analysis of MEMS Resonators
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
    <div>Slides<br><a href="https://sorakondo.github.io/mems-nonlinear-fem/en/">https://sorakondo.github.io/mems-nonlinear-fem/en/</a></div>
  </div>
  <a class="cover-qr" href="https://sorakondo.github.io/mems-nonlinear-fem/en/">
    <span style="color: #000">Slides</span>
    <img src="/slides-qr-en.png" alt="QR code that opens the published slides" width="111" height="111">
  </a>
</div>

::title::

*Nonlinear* Finite Element Analysis of MEMS Resonators

---
layout: section
no: "01"
eyebrow: Chapter
title: Background
toc: Background — Amplitude-dependent resonance
---

<p class="chapter-topic">Amplitude dependence of the resonance frequency</p>

---
eyebrow: Background
---

# MEMS nonlinearity and design issues

| Device | Nonlinear phenomenon | Impact on design |
|---|---|---|
| [Resonator](https://www.kaajakari.net/~ville/research/nonlinear.shtml) | Resonance frequency depends on amplitude | Frequency stability degrades |
| [Capacitive sensor](https://pmc.ncbi.nlm.nih.gov/articles/PMC6266379/) | Acceleration–output relation loses linearity | Linear measurement range shrinks |
| [Electrostatic actuator](https://www.falco-systems.com/the_electrostatic_actuation_of_MEMS_with_high_voltage_amplifiers.pdf#page=17) | Attraction rises sharply as the gap closes | Pull-in limits displacement |
| [Resonant scanner](https://repositum.tuwien.at/handle/20.500.12708/139138) | Frequency response changes at large amplitude | Scan angle deviates from target |

We study how the drive voltage changes the peak frequency of a **resonator** (the frequency of maximum amplitude).

---
eyebrow: Background
---

# Drive voltage and frequency shift

![Sparselizard full beam — linear and nonlinear frequency responses](/response.png)

---
eyebrow: Background
---

# Duffing equation

<div class="duffing">

Add a cubic term in the displacement $x$ to the restoring force.

$$
m\ddot x+c\dot x+kx+\textcolor{#6333CC}{\boldsymbol{k_3x^3}}=F\cos\omega t
$$

<div class="duffing-figures">
<figure>
<figcaption>Spring–mass–damper model</figcaption>
<img src="/spring-mass-damper.png" alt="Mass m connected to a spring of stiffness k and a damper of coefficient c, driven by the external force F(t) with displacement x(t)">
</figure>
<figure>
<figcaption>Frequency response</figcaption>
<svg viewBox="0 -16 420 206" role="img" aria-label="Displacement amplitude versus drive frequency. Compared with the linear response, the softening peak leans to lower frequencies and the hardening peak to higher frequencies">
  <path d="M34 33V154H405m-7-4 7 4-7 4M30 40l4-7 4 7" fill="none" stroke="#35313b" stroke-width="1.5" />
  <!-- First-harmonic approximation near resonance. Normalized amplitude r = 1/√(1+t²), detuning = t + (0, ±82/22) r² -->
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

- As amplitude grows, the resonance curve leans to higher frequency for $k_3>0$ (hardening) and lower for $k_3<0$ (softening).

</v-clicks>

</div>

---
eyebrow: Background
layout: image-left
image: /mode_paraview.png
alt: First out-of-plane mode
frame: false
title: Amplitude and peak frequency of a clamped–clamped beam
---

**Piezoelectrically driven doubly clamped beam**

We compute the out-of-plane amplitude at the beam center in the first out-of-plane bending mode.

**Quantity evaluated by 3D FEM**

Internal forces follow from the deformation of each layer and the elasticity of Si. For each voltage, we identify the steady-state peak frequency.

---
eyebrow: Background
---

# Purpose of this seminar

<div class="objective">

**Explain how beam deflection leads to the peak shift, linking equations to C++.**

- **Target**　First out-of-plane bending mode of a piezo-driven doubly clamped beam; center amplitude.
- **Formulation**　Geometric nonlinearity in all layers and material nonlinearity of single-crystal Si;<br>each weak-form term is mapped to the [Sparselizard C++ code](https://github.com/sorakondo/mems-nonlinear-fem/blob/main/examples/doubly-clamped-beam/src/main.cpp).
- **Numerics**　Harmonic balance method (HBM) for the periodic steady state; Newton–Raphson method (NRM) for the nonlinear equations.

<div class="objective-flow">
<figure>
<svg viewBox="0 0 220 120" role="img" aria-label="Three-dimensional doubly clamped beam with Si, AlN and Au layers">
  <g stroke="#35313b" stroke-width="1" stroke-linejoin="round">
    <!-- Left clamp -->
    <path d="M8.8 44.4 20 46V92L8.8 90.4Z" fill="#b8b3bf" />
    <path d="M8.8 44.4 48.8 22.4 60 24 20 46Z" fill="#d6d2dc" />
    <path d="M20 46 60 24V70L20 92Z" fill="#9d97a6" />
    <!-- Beam -->
    <path d="M20 62 160 82V108L20 88Z" fill="#d9eaf5" />
    <path d="M20 54 160 74V82L20 62Z" fill="#96d6cb" />
    <path d="M20 50 160 70V74L20 54Z" fill="#ffcf72" />
    <path d="M20 50 60 28 200 48 160 70Z" fill="#ffe0a3" />
    <!-- Right clamp -->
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
toc: Simulation workflow — Model and drive conditions
---

<p class="chapter-topic">Analysis model and drive conditions</p>

---
eyebrow: Simulation workflow
---

# Analysis flow

| Stage | Task | Output |
|---|---|---|
| Gmsh | Geometry definition and meshing | Finite element mesh |
| Sparselizard | Materials, boundary conditions, linear and nonlinear analysis | Displacement and potential |
| ParaView | Visualization of mode shape and axial strain | First bending mode, axial strain field |
| Python | Extraction of resonance frequency and amplitude | Frequency response curves |

**Frequency response**　Excitation frequency versus the fundamental amplitude $A_z$ of the center out-of-plane displacement

---
eyebrow: Simulation workflow
layout: image-left
image: /beam.png
alt: Clamped beam and electrode interfaces
frame: false
ratio: "3:2"
title: Beam clamping and AC drive
---


| Layer | Role | Thickness |
|---|---|---:|
| Au | Top electrode | 0.1 µm |
| AlN | Piezoelectric layer | 0.5 µm |
| Si | Substrate | 2.0 µm |

In-plane expansion and contraction of the AlN layer bends the beam.

---
layout: section
no: "03"
eyebrow: Chapter
title: Linear FEM
toc: Linear FEM — Piezoelectric coupling and linear response
---

<p class="chapter-topic">Piezoelectric coupling and linear response</p>

---
eyebrow: Linear FEM
layout: two-cols
align: center
title: Piezoelectric matrix and electromechanical coupling
---

**Mechanical**　Small strain follows from the displacement gradient.

$$
\varepsilon=\tfrac12(\nabla u+\nabla u^T)
$$

In AlN, the electric field also contributes to stress.

$$
\sigma=H\varepsilon-\textcolor{#6333CC}{\boldsymbol{C_p}}\,\mathcal E
$$

::right::

**Electrical**　Electric field follows from the potential gradient.

$$
\mathcal E=-\nabla v
$$

Strain also contributes to electric displacement.

$$
D=\textcolor{#6333CC}{\boldsymbol{C_p^T}}\,\varepsilon+\kappa\mathcal E
$$

---
eyebrow: Linear FEM
---

# Deriving the weak form

| | Whole beam $\Omega$ | Piezoelectric layer $\Omega_p$ |
|---|---|---|
| Governing equation | $\rho\ddot u=\nabla\cdot(\sigma+\sigma_d)$ | $\nabla\cdot D=0$ |
| Test function | $\delta u=0$ on clamped ends | $\delta v=0$ on electrodes |
| Natural boundary condition | Zero traction on free surfaces | $D\cdot n=0$ on insulating surfaces |

$$
\begin{aligned}
-\int_\Omega \rho\ddot u\cdot\delta u\,dV
-\int_\Omega(\sigma+\sigma_d)\cdot\varepsilon(\delta u)\,dV&=0\\
\int_{\Omega_p}D\cdot\nabla\delta v\,dV&=0
\end{aligned}
$$

$\sigma_d=\beta H\dot\varepsilon$ is the stress due to stiffness-proportional damping.

---
eyebrow: Linear FEM
clicks: 4
---

# Structure of the linear analysis code

<div class="code-overview">
<div class="code-overview-physics">
<div :class="{ on: $clicks === 0 }">

**A1　Fields and boundary conditions**

$u=0$ at both ends. Top $v=V_{\rm ac}\cos\omega t$, bottom $v=0$

</div>
<div :class="{ on: $clicks === 1 }">

**A2　Constitutive laws and constants**

$\sigma=H\varepsilon-C_p\mathcal E$<br>
$D=C_p^T\varepsilon+\kappa\mathcal E$

</div>
<div :class="{ on: $clicks === 2 }">

**B　Short-circuit eigenanalysis**

$K\phi=\lambda M\phi$

</div>
<div :class="{ on: $clicks === 3 }">

**C　Weak form**

$-\int_\Omega\rho\ddot u\cdot\delta u-\int_\Omega(\sigma+\sigma_d)\cdot\varepsilon(\delta u)=0$<br>
$\int_{\Omega_p}D\cdot\nabla\delta v=0$

</div>
<div :class="{ on: $clicks >= 4 }">

**D　Linear response**

$A_{\rm lin}(f)x=b(V_{\rm ac})$

</div>
</div>

```cpp {1-6|7-14|15-18|19-27|28-31}
// A1  Mesh, unknown fields, boundary conditions
mesh mymesh("beam.msh");
field u("h1xyz",{1,2,3,4,5}), v("h1",{1,2,3,4,5});
u.setconstraint(clamp);
v.setconstraint(ground, 0);
v.setport(plus, Vp, Qp);
// A2  Material constants and elasticity matrices
parameter rho; rho|au = 19300; rho|aln = 3255; rho|si = 2330;
expression Kaln(3,3,{9.5, 9.5, 9.5}); Kaln = Kaln * eps0;
expression Caln(6,3,{0,0,-0.58, 0,0,-0.58, 0,0,1.55, /* … */});
expression Hau(6,6,{201.6417e9, 169.6747e9, 169.6747e9, 0, 0, 0, /* … */});
expression Haln(6,6,{410.5e9, 148.5e9, 98.9e9, 0, 0, 0, /* … */});
const double c11=silicon.values.at(0), c12=silicon.values.at(1), c44=silicon.values.at(2);
expression Hsi(6,6,{c11,c12,c12,0,0,0, /* … */ 0,0,0,0,0,c44});
// B  Short-circuit eigenanalysis
modes.generate();
eigenvalue eig(modes.K(),modes.M());
eig.compute(4,0.0);
// C  Voltage and frequency sweep, weak form
for (double Pin : drivePowers) {
    double Vin=std::sqrt(Pin*Zref);
    for (int k=first;k<=lastIndex;k++) {
        double fd=f0*(1+k/(4*Q));
        setfundamentalfrequency(fd);
        formulation piezo;
        piezo += Vp.harmonic(3) - Vin; // cos(wt) component
        piezo += integral(si,   predefinedelasticity(dof(u), tf(u), Hsi),   0, 1);
        // D  Solve and record the linear response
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
title: Displacement constraints
---

**Clamped ends**　$u=\mathbf 0$ on both end faces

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
title: Potential conditions on the AlN layer
---

**Top**　$v=V_{\rm ac}\cos\omega t$<br>
**Bottom**　$v=0$

```cpp {1-2|3-4|5|all}
u.setorder(mecadomain, 2);
v.setorder(elecdomain, 2);
v.setconstraint(ground, 0);
v.setport(plus, Vp, Qp);
piezo += Vp.harmonic(3) - Vin;
```

Quadratic interpolation: displacement in all layers, potential in AlN. ID 3 is the fundamental cosine component.

---
eyebrow: Linear FEM  /  A2  Materials
layout: two-cols
align: center
title: Stress in each layer
---

| Layer | Density [kg/m³] | Elasticity matrix |
|---|---:|---|
| Si | 2,330 | `Hsi` |
| AlN | 3,255 | `Haln` |
| Au | 19,300 | `Hau` |

$\sigma_{\rm elastic}=H\varepsilon$ uses engineering shear strain.

::right::

**Single-crystal Si**　3 independent constants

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

# Weak form of the equation of motion: 4 terms

$$
\begin{aligned}
-\int_\Omega\rho\ddot u\cdot\delta u\,dV
-\int_\Omega H\varepsilon(u)\cdot\varepsilon(\delta u)\,dV&\\
-\int_\Omega\beta H\varepsilon(\dot u)\cdot\varepsilon(\delta u)\,dV
-\textcolor{#6333CC}{\boldsymbol{\int_{\Omega_p}C_p\nabla v\cdot\varepsilon(\delta u)\,dV}}&=0
\end{aligned}
$$

| Weak-form term (order of left-hand side) | Code inside `integral` |
|---|---|
| Inertia　$-\rho\ddot u\cdot\delta u$ | `-rho*dtdt(dof(u))*tf(u)` |
| Elasticity　$-H\varepsilon(u)\cdot\varepsilon(\delta u)$ | `predefinedelasticity(dof(u), tf(u), Haln)` |
| Damping　$-\beta H\varepsilon(\dot u)\cdot\varepsilon(\delta u)$ | `beta*predefinedelasticity(dt(dof(u)), tf(u), Haln)` |
| **Piezo coupling**　$-C_p\nabla v\cdot\varepsilon(\delta u)$ | `-(Caln*grad(dof(v)))*strain(tf(u))` |

The test function $\delta u$ is `tf(u)`. Elasticity and damping show AlN; `predefinedelasticity` includes the minus sign.

---
eyebrow: Linear FEM  /  C  Electric balance
---

# Weak form of Gauss's law: 2 terms

$$
-\int_{\Omega_p}(\kappa\nabla v)\cdot\nabla\delta v\,dV
+\textcolor{#6333CC}{\boldsymbol{\int_{\Omega_p}(C_p^T\varepsilon(u))\cdot\nabla\delta v\,dV}}=0
$$

| Weak-form term (order of left-hand side) | Code inside `integral` |
|---|---|
| Dielectric　$-(\kappa\nabla v)\cdot\nabla\delta v$ | `-(Kaln*grad(dof(v)))*grad(tf(v))` |
| **Piezo coupling**　$+(C_p^T\varepsilon)\cdot\nabla\delta v$ | `+(transpose(Caln)*strain(dof(u)))*grad(tf(v))` |

The test function $\delta v$ is `tf(v)`. The piezo matrix appears as $C_p^T$, the transpose of the mechanical $C_p$.

Both terms join the mechanics in `piezo`; displacement and potential are solved together.

---
eyebrow: Linear FEM  /  D  Frequency response
layout: image-left
image: /linear.png
alt: Sparselizard full beam — linear response
frame: false
title: Linear analysis results
---

$$
A_{\rm lin}(f)x=b(V_{\rm ac})
$$

```cpp
piezo.generate({0,1});
vec x=solve(piezo.A(),piezo.b());
```

Doubling the drive voltage from 50 to 100 mV doubled the peak amplitude from **5.85 to 11.70 nm**.

In a 33-point sweep at about 155 Hz spacing, all 6 cases peaked at the short-circuit first bending natural frequency, **12.402009 MHz**.

---
layout: section
no: "04"
eyebrow: Chapter
title: Nonlinear FEM
toc: Nonlinear FEM — Finite deformation and Si elasticity
---

<p class="chapter-topic">Finite deformation and higher-order elasticity of Si</p>

---
eyebrow: Nonlinear FEM
---

# Sources of nonlinearity

<div class="nl-factors">
<div>

## Geometric nonlinearity

**Displacement → strain** (all layers)

$$
E=\tfrac12(G+G^T)+\textcolor{#6333CC}{\boldsymbol{\tfrac12 G^TG}},\quad G=\nabla_X u
$$

Large deflection stretches the beam axially, so the **quadratic displacement terms** cannot be neglected.

</div>
<div v-click>

## Material nonlinearity

**Strain → stress** (single-crystal Si)

$$
S_1=c_{11}E_1+\textcolor{#6333CC}{\boldsymbol{\tfrac12c_{111}E_1^2+\tfrac16c_{1111}E_1^3}}
$$

Stress is not proportional to strain; the **tangent modulus** varies with strain (uniaxial example).

</div>
</div>

---
eyebrow: Nonlinear FEM
clicks: 3
---

# 3 additions to the linear analysis code

<div class="code-extend">
<div class="code-extend-steps">
<div class="base">

**A1, A2, B**　Same as linear

</div>
<div :class="{ on: $clicks === 0 || $clicks === 1 }">

**＋E　Strain and stress**

Define finite strain, stress and material tangent

</div>
<div :class="{ on: $clicks === 0 || $clicks === 2 }">

**＋C　Nonlinear weak-form term**

Iterations use nonlinear term `2` instead of linear term `1`

</div>
<div :class="{ on: $clicks === 0 || $clicks === 3 }">

**＋F　Newton iteration**

Start from linear solution D and re-solve until convergence

</div>
</div>

```cpp {3-6,10-11,15-21|3-6|10-11|15-21}
// A1, A2  Fields, boundary conditions, constants
// B  Short-circuit eigenanalysis
// E  Finite strain, stress, material tangent
expression E=greenlagrangestrain(u);
auto law=material(E,Hsi,highOrder);
expression offset=law.stress-law.tangent*E;
// C  Weak form (Si elastic term shown)
piezo += integral(mecadomain, -rho*dtdt(dof(u))*tf(u), 0, 0);
piezo += integral(si, predefinedelasticity(dof(u), tf(u), Hsi), 0, 1);
piezo += integral(si, nHB,
    predefinedelasticity(dof(u), tf(u), u, law.tangent, offset), 0, 2);
// D  Linear solution
piezo.generate({0,1});
vec x=solve(piezo.A(),piezo.b());
// F  Newton iteration
setFields(x);
while (it<maxiter) {
    piezo.generate({0,2});
    // … solve, convergence check, relaxed update
    setFields(x);
}
```

</div>

---
eyebrow: Nonlinear FEM
---

# Axial strain due to deflection

With the displacement gradient $G=\nabla_X u$, the Green–Lagrange strain is

$$
E=\underbrace{\tfrac12(G+G^T)}_{\varepsilon}+\textcolor{#6333CC}{\boldsymbol{\tfrac12 G^TG}}
$$

With $X$ along the beam and $z$ out of plane, the square of the deflection slope appears in the axial strain.

$$
E_{XX}=u_{x,X}+\tfrac12\left(u_{x,X}^2+u_{y,X}^2+\textcolor{#6333CC}{\boldsymbol{u_{z,X}^2}}\right)
$$

```cpp {1|2-3|all}
expression E=greenlagrangestrain(u);
// … first component inside greenlagrangestrain
dxcompxu + 0.5*(pow(dxcompxu,2) + pow(dxcompyu,2) + pow(dxcompzu,2)),
```

---
eyebrow: Nonlinear FEM
---

# Finite deformation and piezoelectric coupling

The piezoelectric matrix $C_p$ is constant; the test-function gradient is $T=\nabla_X\delta u$.

| AlN coupling term | Small deformation | Finite deformation |
|---|---|---|
| Mechanical | $-(C_p\nabla v)\cdot\delta\varepsilon$ | $-(C_p\nabla v)\cdot\textcolor{#6333CC}{\boldsymbol{\delta E}}$ |
| Electrical | $(C_p^T\varepsilon)\cdot\nabla\delta v$ | $(C_p^T \textcolor{#6333CC}{\boldsymbol{E}})\cdot\nabla\delta v$ |

$$
\delta E=\mathrm{sym}(T+G^TT),\qquad E=\mathrm{sym}(G)+\tfrac12 G^TG
$$

Both the **virtual strain $\delta E$** and the **current strain $E$** depend on the displacement.

---
eyebrow: Nonlinear FEM
layout: two-cols
align: center
ratio: "2:3"
title: Virtual strain and current strain
---

**Mechanical**

`variation(g,t)` differentiates $E$ in the test-function direction.

**Electrical**

`greenlagrangestrain(g)` evaluates the current $E$.

::right::

```cpp {1-2|4-5|7-8|all}
// inside variation(g,t)
return strain(dw+transpose(g)*dw);

// first term of piezoMechanical
-(C*grad(dof(v)))*variation(g,t)

// current-strain term of piezoElectrical
(transpose(C)*greenlagrangestrain(g))*grad(tf(v))
```

Newton increment terms are omitted. `C` is the AlN piezoelectric matrix `Caln`.

---
eyebrow: Nonlinear FEM
---

# Higher-order elastic constants of Si

At 25 °C with no free electrons, the carrier correction is zero, but the host higher-order terms remain.

| Elastic constant | Array index | Axial component | Use |
|---|---|---|---|
| 2nd order | 0–2 | $c_{11}$ | Builds `Hsi` |
| 3rd order | 3–8 | $c_{111}=-795$ GPa | Quadratic stress term |
| 4th order | 9–19 | $c_{1111}=612.74$ GPa | Cubic stress term |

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
title: Strain dependence of the tangent modulus
---

When only $E_1=E_{XX}$ is nonzero, the axial second Piola–Kirchhoff stress is

$$
S_1=c_{11}E_1+\tfrac12 c_{111}E_1^2+\tfrac16 c_{1111}E_1^3
$$

The **material tangent** is the slope of the stress–strain curve.

$$
\frac{dS_1}{dE_1}=c_{11}+c_{111}E_1+\tfrac12c_{1111}E_1^2
$$

The 3.5% strain in the figure only illustrates the tangent.

---
eyebrow: Nonlinear FEM
---

# Higher-order elasticity in stress and tangent

`material` first computes the tangent contribution `term` from the number of constant indices $r$.

```cpp {1-2|3|4|all}
expression term = c*E.at(ij[2],0);
if (ij.size()==4) term = 0.5*term*E.at(ij[3],0);
H[k] = H[k]+term;
S[i] = S[i]+(1.0/(ij.size()-1))*term*E.at(j,0);
```

| Uniaxial strain example | Added to tangent | Added to stress |
|---|---|---|
| $r=3$ | $c_{111}E_1$ | $c_{111}E_1^2/2$ |
| $r=4$ | $c_{1111}E_1^2/2$ | $c_{1111}E_1^3/6$ |

$H_{\rm Si}$ is added to the tangent and $H_{\rm Si}E$ to the stress.

---
eyebrow: Nonlinear FEM
layout: image-left
image: /material_tangent.png
alt: Tangent and stress offset
frame: false
title: Recovering stress from the tangent intercept
---

The stress is linearized with the tangent $H_T=\partial S/\partial E$ at strain $E$.

$$
S_{\rm tan}(E')=H_TE'+\underbrace{(S-H_TE)}_{\rm offset}
$$

```cpp
expression offset=law.stress-law.tangent*E;
```

With this intercept, the approximation equals the original stress $S$ at $E'=E$.

---
eyebrow: Nonlinear FEM
layout: two-cols
align: center
ratio: "2:3"
title: Sign and code of the linear elastic term
---

**Inner product of stress and virtual strain**

$$
-(H\varepsilon(u))\cdot\varepsilon(\delta u)
$$

`dof(u)` is the unknown displacement and `tf(u)` the test function.

::right::

**Caller**　Passes the AlN elasticity matrix.

```cpp
predefinedelasticity(dof(u), tf(u), Haln)
```

**[Linear elastic term in Sparselizard](https://github.com/halbux/sparselizard/blob/e536ff15905556400909b47c4ff3df405e288b44/src/expression/operation/sl.cpp#L2745-L2752)**

```cpp
return -( H*strain(dofu) ) * strain(tfu);
```

The $xy$ component of `strain` is the engineering shear strain $u_{x,y}+u_{y,x}$.

---
eyebrow: Nonlinear FEM
---

# Computing the stiffness matrix and residual

```cpp {1|3-4|5|all}
predefinedelasticity(dof(u), tf(u), u, law.tangent, offset)
// … Sparselizard finite-deformation branch
expression Ei = greenlagrangestrain(gradu);
expression Si = H*Ei;
return -(H*ei)*deltae - (Si+prestress)*deltaeta - (Si+prestress)*deltae;
```

| [Expression in the function](https://github.com/halbux/sparselizard/blob/e536ff15905556400909b47c4ff3df405e288b44/src/expression/operation/sl.cpp#L2870-L2917) | Role |
|---|---|
| `-(H*ei)*deltae` | Material stiffness (stress increment from the material tangent) |
| `-(Si+prestress)*deltaeta` | Geometric stiffness (current stress × change in virtual strain) |
| `-(Si+prestress)*deltae` | Residual (internal force from current stress) |

---
layout: section
no: "05"
eyebrow: Chapter
title: Periodic response
toc: Periodic response — Harmonic balance and Newton
---

<p class="chapter-topic">Harmonic balance and Newton methods</p>

---
eyebrow: Periodic response
---

# Discretized equations and periodic solution

The unknowns are the time-varying nodal displacements $u_h$ and potentials $v_h$.

$$
\begin{aligned}
M\ddot u_h+C_d\dot u_h+f_{\rm int}(u_h,v_h)&=f_{\rm ext}(t)\\
r_{\rm elec}(u_h,v_h,t)&=0
\end{aligned}
$$

The drive voltage is an electrode boundary condition; $f_{\rm int}$ contains the nonlinear restoring force.

1. The **harmonic balance method** represents the periodic waveform by finitely many harmonic coefficients $x$.
2. The **Newton method** solves the nonlinear equations $R(x;f_d)=0$ at each frequency.

---
eyebrow: Periodic response
layout: image-left
image: /harmonics.png
alt: Illustrative harmonic decomposition
frame: false
title: Steady-state analysis by harmonic balance
---

At $Q=20\,000$, transients persist for a long time. We assume a periodic solution and zero the residual projected on each basis function.

$$
u(t)\approx u_0+\sum_{j=1}^2(s_j\sin j\omega t+c_j\cos j\omega t)
$$

Products of fundamentals generate a DC component and the 2nd harmonic.

$$
\cos^2\omega t=\tfrac12(1+\cos 2\omega t)
$$

---
eyebrow: Periodic response
---

# Fundamental amplitude and phase

| Harmonic ID | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| Basis | $1$ | $\sin\omega t$ | $\cos\omega t$ | $\sin2\omega t$ | $\cos2\omega t$ |
| Voltage coefficient | 0 | 0 | $V_{\rm ac}$ | 0 | 0 |

$$
A_z=\sqrt{c_1^2+s_1^2},\qquad \phi=\operatorname{atan2}(-s_1,c_1)
$$

```cpp {1|2|all}
double c=component(3), s=component(2);
csv << "," << std::hypot(c,s) << "," << std::atan2(-s,c);
```

The sine coefficient of $A_z\cos(\omega t+\phi)$ is $s_1=-A_z\sin\phi$.

---
eyebrow: Periodic response
layout: image-left
image: /newton.png
alt: Newton step for a scalar residual
frame: false
title: Newton update formula
---

With 1 degree of freedom, the tangent crosses the horizontal axis at $x^*=x-R(x)/R'(x)$.

For the coupled system, with $J=\partial R/\partial x$,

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
title: Linearizing the piezoelectric coupling
---

**Mechanical**

With $\Delta G=\nabla_X(u^*-u)$, the virtual strain changes by $\mathrm{sym}(\Delta G^T T)$.

**Electrical**

Add $\mathrm{sym}(\Delta G+G^T\Delta G)$ to the current strain $E$.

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

`grad(dof(u))-g` corresponds to $\Delta G$.

---
eyebrow: Periodic response
layout: two-cols
align: center
ratio: "2:3"
title: Convergence by update and residual
---

**Relative update**

$$
\frac{\|x^*-x\|_\infty}{\|x\|_\infty}<10^{-3}
$$

**Relative residual**

$$
\frac{\|b-Ax\|_2}{\|b\|_2}<10^{-6}
$$

The current residual is obtained from $b-Ax=-R(x)$.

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

If both criteria hold, **$x$ before the update** is the converged solution.

---
eyebrow: Periodic response
---

# Step relaxation and tangent reassembly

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

- The relaxation factor starts at 0.7: ×0.5 if the update grows, otherwise ×1.1.
- Update displacement and potential and reassemble the tangent. No convergence in **200 iterations** is recorded.

---
layout: section
no: "06"
eyebrow: Chapter
title: Frequency sweep
toc: Frequency sweep — Forced-response peaks
---

<p class="chapter-topic">Comparing forced-response peaks</p>

---
eyebrow: Frequency sweep
---

# Drive conditions and sweep range

| Item | Setting |
|---|---|
| Drive voltage amplitude $V_{\rm ac}$ | 50, 100, 150, 200, 300, 500 mV |
| Center frequency $f_0$ | 12.402009 MHz (first bending, short circuit) |
| Computed points | 33 frequencies per voltage, 198 in total |

$$
f_d=f_0\left(1+\frac{k}{4Q}\right),\qquad k=-16,\ldots,16,\quad Q=20\,000
$$

Points are $f_0/(4Q)\approx155$ Hz apart. We sweep upward in frequency, starting each point from the last converged solution.

---
eyebrow: Frequency sweep
clicks: 2
---

# Recompute failed points from linear solution

<div class="code-extend">
<div class="code-extend-steps">
<div :class="{ on: $clicks === 0 }">

**1　Choose the initial guess**

Use the last converged solution if any; otherwise the linear one

</div>
<div :class="{ on: $clicks === 1 }">

**2　Record convergence**

On failure `usePrevious` stays `false`, so the next frequency starts from the linear solution

</div>
<div :class="{ on: $clicks >= 2 }">

**3　Recompute failed points**

Python runs one point with `BEAM_K`. With no previous solution, it starts from the linear one

</div>
<div class="base">

**Result**　1 point (500 mV, 12.403714 MHz) recomputed; all 198 converged

</div>
</div>
<div class="retry-code">

```cpp {1-2|3,7-10|none}{at:1}
vec x=solve(piezo.A(),piezo.b());   // linear solution
if (usePrevious) x=previous;        // last converged one
usePrevious=false;
// … set up relaxation factor etc.
while (it<maxiter) {
    // … Newton iteration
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

# Comparing nonlinear response peaks

<div class="sweep-results">

![Nonlinear frequency responses with the peak locus](/nonlinear.png)

<div>

| Voltage<br>[mV] | Linear amp.<br>[nm] | Nonlinear amp.<br>[nm] | Nonlinear peak<br>[MHz] | Shift from 50 mV<br>[Hz] |
|---:|---:|---:|---:|---:|
| 50 | 5.85 | 5.84 | 12.402009 | 0 |
| 100 | 11.70 | 11.46 | 12.402009 | 0 |
| 150 | 17.55 | 17.54 | 12.402164 | 155 |
| 200 | 23.40 | 23.01 | 12.402319 | 310 |
| 300 | 35.10 | 34.79 | 12.402629 | 620 |
| 500 | 58.50 | 57.78 | 12.403559 | 1,550 |

Linear peaks stay at 12.402009 MHz. Nonlinear peaks move higher with voltage. The diamond is the recomputed point.

</div>
</div>

---
eyebrow: Frequency sweep
layout: image-left
image: /shift.png
alt: Sparselizard full beam — shift relative to 50 mV
frame: false
ratio: "3:2"
title: Peak frequency rises by about 1.55 kHz
---

**Two low-voltage cases**

Their peaks fell on the same sweep point. Resolving differences below 155 Hz requires a finer sweep.

**Maximum voltage**

Relative to the lowest voltage, amplitude rose from 5.84 to 57.78 nm and the peak frequency by 1,550 Hz (10 sweep steps).

---
layout: section
no: "07"
eyebrow: Chapter
title: Summary
toc: Summary — Conclusions and verification tasks
---

<p class="chapter-topic">Conclusions and verification tasks</p>

---
eyebrow: Summary
---

# Hardening trend in the full-beam model

| | Linear FEM | Nonlinear FEM |
|---|---|---|
| Strain | $\mathrm{sym}(G)$ | Adds $G^TG/2$ in all layers |
| Si elasticity | Constant $H_{\rm Si}$ | Stress $S(E)$ and material tangent $H_T$ |
| Periodic response | Direct solve for harmonics | Iterative Newton solve |
| Peak frequency | Constant at 12.402009 MHz | 12.402009 → 12.403559 MHz |

Raising the drive voltage **from 50 mV to 500 mV** moved the nonlinear response peak **about 1.55 kHz** higher. Peaks were taken from sweep points spaced about 155 Hz apart.

Next, we will re-sweep near the peaks and examine branch stability.

---
layout: section
no: "A"
eyebrow: Appendix
title: Appendix
---

<p class="chapter-topic">Supplementary material</p>

---
eyebrow: Appendix A  /  Weak form
---

# When the boundary integrals vanish

With the total stress $\Sigma=\sigma+\sigma_d$, the divergence theorem splits volume and boundary integrals.

$$
\int_\Omega(\nabla\cdot\Sigma)\cdot\delta u\,dV
=\int_{\partial\Omega}(\Sigma n)\cdot\delta u\,dA
-\int_\Omega\Sigma:\nabla\delta u\,dV
$$

The boundary term vanishes: $\delta u=0$ on clamped ends and $\Sigma n=0$ on free surfaces.

$$
\int_{\Omega_p}(\nabla\cdot D)\delta v\,dV
=\int_{\partial\Omega_p}(D\cdot n)\delta v\,dA-\int_{\Omega_p}D\cdot\nabla\delta v\,dV
$$

$\delta v=0$ on electrodes and $D\cdot n=0$ on insulating surfaces.

---
eyebrow: Appendix B  /  Silicon
---

# Carrier correction of Si elastic constants

Strain shifts the energy of each conduction-band valley, and electron redistribution among valleys affects the elastic constants.

$$
C^{(r)}(T,n)=C_{\rm host}^{(r)}(T)+\Delta C^{(r)}(T,n),\qquad r=2,3,4
$$

- Host 2nd-order constants depend on temperature; 3rd and 4th order are constant.
- Electron concentration and temperature are uniform, and valleys equilibrate faster than the vibration period.
- Here $n=0$, so only the host contributes.

[Derivation of the carrier correction / Moskovtsev & Dykman](https://arxiv.org/abs/1611.09912)

---
eyebrow: Appendix C  /  Tangent verification
---

# Checking the tangent by central differences

`checkMaterial()` uses a mixed strain including shear and test coefficients.

$$
(H_T)_{ij}\approx\frac{S_i(E+h e_j)-S_i(E-h e_j)}{2h},\qquad h=10^{-5}
$$

```cpp
auto ep=e, em=e;
ep[j]=e[j]+h;
em[j]=e[j]-h;
auto plus=law(ep), minus=law(em);
```

The 6 stress components are differenced in each direction $j$, checking that the absolute difference from the analytic tangent is below $10^{-7}$.

---
eyebrow: Appendix D  /  Validation
---

# Convergence and accuracy of peak estimation

| Check | Method |
|---|---|
| Accuracy of peak location | Check missing points and maxima at sweep ends; refine around interior maxima |
| Mesh dependence | Refine the mesh and compare center amplitude and peak location |
| Harmonic truncation order | Add harmonics and compare center amplitude and peak location |
| History dependence, unstable branches | Reverse sweep, branch tracking, dynamic stability analysis |

**All 198 points converged**, and **all 6 cases peaked inside the sweep range**.

---
eyebrow: Appendix E  /  Eigenmodes
layout: image-left
image: /mode_section.png
alt: First bending mode and normalized axial strain
frame: false
title: First out-of-plane bending mode (short circuit)
---

$$
K\phi_i=\lambda_i M\phi_i,\quad f_i=\sqrt{\lambda_i}/(2\pi)
$$

```cpp
eigenvalue eig(modes.K(),modes.M());
eig.compute(4,0.0);
```

Among modes with $\lambda_i>0$ whose center out-of-plane displacement is at least half the maximum displacement norm, we select the lowest frequency.

The natural frequency with 72 hexahedral elements is **12.402009 MHz**.
