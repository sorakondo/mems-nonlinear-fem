#include "sparselizard.h"
#include "nonlinear_stiffness/Si_cij_nonlinear.h"
#include <cstdlib>
#include <iomanip>
#include <string>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <set>
#include <array>
#include <filesystem>
#include <complex>
#include <algorithm>
#include <cmath>
using namespace sl;

// Expand cubic symmetry by permuting the three axes. Voigt 4,5,6
// denote engineering shear on the plane normal to axis 1,2,3.
struct Silicon {
    expression stress, tangent;
};

Silicon material(expression E, expression C2,
                 const std::vector<std::pair<std::string,double>>& constants)
{
    std::vector<expression> S(6,0.0), H(36,0.0);
    for (auto [key,c] : constants) {
        std::set<std::vector<int>> indices;
        std::array<int,3> axes{0,1,2};
        do {
            std::vector<int> ij;
            for (char digit : key) {
                int k = digit-'1';
                ij.push_back(axes[k%3] + (k>=3 ? 3 : 0));
            }
            std::sort(ij.begin(),ij.end());
            do { indices.insert(ij); } while (std::next_permutation(ij.begin(),ij.end()));
        } while (std::next_permutation(axes.begin(),axes.end()));
        for (const auto& ij : indices) {
            int i = ij[0], j = ij[1], k = 6*i+j;
            expression term = c*E.at(ij[2],0);
            if (ij.size()==4) term = 0.5*term*E.at(ij[3],0);
            H[k] = H[k]+term;
            S[i] = S[i]+(1.0/(ij.size()-1))*term*E.at(j,0);
        }
    }
    return {C2*E+expression(6,1,S), C2+expression(6,6,H)};
}

// Test all 36 derivatives at a mixed strain state, including shear.
void checkMaterial()
{
    expression C2(6,6,{1,1,1,1,1,1});
    auto law = [&](std::vector<expression> e) {
        return material(expression(6,1,e),C2,{
            {"111",6},{"112",3},{"123",2},{"144",4},{"155",1},{"456",5},
            {"1111",12},{"1112",3},{"1122",4},{"1123",5},{"1144",2},
            {"1155",6},{"1255",4},{"1266",3},{"1456",5},{"4444",6},{"4455",1}
        });
    };
    auto axial=law({0.5,0,0,0,0,0});
    if (std::abs(axial.stress.at(0,0).evaluate()-1.5)>1e-10)
        throw std::runtime_error("Incorrect uniaxial stress");
    std::vector<expression> e{0.1,-0.2,0.3,-0.4,0.5,0.6};
    auto base=law(e);
    const double h=1e-5;
    for (int j=0;j<6;j++) {
        auto ep=e, em=e;
        ep[j]=e[j]+h;
        em[j]=e[j]-h;
        auto plus=law(ep), minus=law(em);
        for (int i=0;i<6;i++) {
            double fd=(plus.stress.at(i,0).evaluate()-minus.stress.at(i,0).evaluate())/(2*h);
            if (!(std::abs(fd-base.tangent.at(i,j).evaluate())<1e-7))
                throw std::runtime_error("Inconsistent silicon tangent");
        }
    }
}

void checkCarrierCoefficients()
{
    using namespace PhysicalConstants;
    const double pi=std::acos(-1.0);
    const double thermalEnergy=298.15*k_B_SI;
    // At mu = 0 the normalized Fermi-Dirac integral and its derivatives
    // follow from the Dirichlet eta function.
    auto dirichletEta=[](double s) { return (1.0-std::pow(2.0,1.0-s))*std::riemann_zeta(s); };
    const double density=12.0*dirichletEta(1.5) *
        std::pow(2.0*pi*0.32*m0_SI*thermalEnergy/(h_P_SI*h_P_SI),1.5);
    const auto host=Si_cij_mod_NL234_analytic_SI(25,0,{}).coefficients;
    const auto doped=Si_cij_mod_NL234_analytic_SI(25,density/1e6,{}).coefficients;
    const double r1=dirichletEta(0.5)/dirichletEta(1.5);
    const double r2=dirichletEta(-0.5)/dirichletEta(1.5);
    const double r3=dirichletEta(-1.5)/dirichletEta(1.5);
    const double uniaxial=8.8*eV;
    const double shear=300*eV;
    const double normal3=2*density*std::pow(uniaxial,3)*r2/(27*std::pow(thermalEnergy,2));
    const double shear3=density*uniaxial*shear*r1/(9*thermalEnergy);
    const double normal4=2*density*std::pow(uniaxial,4)*(2*r2*r2/r1-r3)/(27*std::pow(thermalEnergy,3));
    const double mixed4=-density*uniaxial*uniaxial*shear*r2/(27*std::pow(thermalEnergy,2));
    const double shear4=-density*shear*shear*r1/(6*thermalEnergy);
    const std::vector<double> expected{
        normal3,-normal3/2,normal3,shear3,-shear3/2,0,
        normal4,-normal4/2,normal4/2,0,mixed4,-mixed4/2,-mixed4/2,mixed4,0,shear4,-shear4/6
    };
    for (std::size_t i=0;i<expected.size();++i) {
        const double correction=doped.values.at(i+3)-host.values.at(i+3);
        if (!(std::abs(correction-expected[i]) <= 1e-8*std::max(1.0,std::abs(expected[i]))))
            throw std::runtime_error("Incorrect carrier correction for "+doped.names.at(i+3));
    }
}

// Green-Lagrange strain variation in direction dw, in engineering Voigt form.
expression variation(expression g, expression dw)
{
    return strain(dw+transpose(g)*dw);
}

expression piezoMechanical(field u, field v, expression C)
{
    expression g=grad(u), t=grad(tf(u)), stress=C*grad(v);
    g.reuseit();
    return -(C*grad(dof(v)))*variation(g,t)
           -stress*strain(transpose(grad(dof(u))-g)*t);
}

expression piezoElectrical(field u, field v, expression C)
{
    expression g=grad(u);
    g.reuseit();
    return (transpose(C)*(greenlagrangestrain(g)+variation(g,grad(dof(u))-g)))*grad(tf(v));
}

int main(int argc, char** argv)
{
    const std::string mode = argc>1 ? argv[1] : "sweep";
    if (mode=="check" && argc==2) {
        checkCarrierCoefficients();
        mesh testMesh("beam.msh");
        checkMaterial();
        return 0;
    }
    if ((mode!="sweep" && mode!="smoke" && mode!="linear" && mode!="modes" && mode!="coefficients")
        || (argc>2 && argc!=4)) {
        std::cerr << "Usage: beam [sweep|smoke|linear|modes|coefficients] [temperature_C electrons_cm^-3]\n";
        return 1;
    }
    ElasticCoefficients silicon;
    try {
        auto number=[](const std::string& arg) {
            std::size_t end=0;
            const double value=std::stod(arg,&end);
            if (end!=arg.size()) throw std::invalid_argument("Invalid Si input: "+arg);
            return value;
        };
        const double temperature=argc==4 ? number(argv[2]) : 25.0;
        const double density=argc==4 ? number(argv[3]) : 0.0;
        silicon=Si_cij_mod_NL234_analytic_SI(temperature,density,{}).coefficients;
        for (double value : silicon.values)
            if (!std::isfinite(value)) throw std::runtime_error("Nonfinite Si elastic coefficient");
        const auto& c=silicon.values;
        if (!(c.at(0)-c.at(1)>0 && c.at(0)+2*c.at(1)>0 && c.at(2)>0))
            throw std::runtime_error("Unstable linear Si elastic stiffness");
        std::cout << std::setprecision(12) << "Si: T = " << temperature
                  << " degC, n = " << density << " cm^-3\n";
        for (std::size_t i=0;i<silicon.values.size();++i)
            std::cout << silicon.names[i] << " = " << silicon.values[i] << " Pa\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    if (mode=="coefficients") return 0;
    std::filesystem::create_directories("output");
    // Define constant
    const double pi2 = 2 * getpi();//2pi
    const double c0 = 2.99792458e8;//speed of light
    const double mu0 = pi2 * 2e-7;//magnetic constant
    const double eps0 = 1.0 / (c0 * c0 * mu0);//electric constant

    const double Zref=55, Q=20000;
    const int nHB=9; // Fourier coefficients of products, separate from field IDs
    const int maxiter=200;
    const double relres_tol=1e-3, residual_tol=1e-6;
    // The domain regions as defined in .geo file:
    int au = 3, aln= 2, si = 1;
    int plus = 5, ground = 6;
    int clamp = 4;


    // Mesh is exported from GMSH with format 2 ASCII:
    mesh mymesh("beam.msh");
    int mecadomain = selectunion({au, aln, si});
    int elecdomain = selectunion({aln});

    // Nodal shape functions 'h1' for v (the electric potential) and u (the mechanical displacement).
    // Three components are used for u.
    // {1,2,3,4,5} specifies the harmonic balance method to handle each harmonic component (DC, fundamental and second harmonic) simultaneously
    field u("h1xyz",{1,2,3,4,5}), v("h1",{1,2,3,4,5});

    // Use interpolation order:
    u.setorder(mecadomain, 2);
    v.setorder(elecdomain, 2);

    // Set boundary condition:
    u.setconstraint(clamp);
    v.setconstraint(ground, 0);

    // Definition and assignment of electrical ports (terminals)
    // Vp: Voltage port for each harmonic component (input terminal)
    // Qp: Charge port for each harmonic component (output terminal)
    // v.setport(plus, Vp, Qp) assigns these ports to the "plus" region (electrode)
    port Vp({1,2,3,4,5}), Qp({1,2,3,4,5});
    v.setport(plus, Vp, Qp);

    // density [kg/m^3]:
    parameter rho;
    rho|au   = 19300;
    rho|aln  =  3255;
    rho|si   =  2330;

    // Relative permittivity matrix: // Define the relative permittivity matrix for AlN
    expression Kaln(3,3,{9.5, 9.5, 9.5});
    Kaln  = Kaln  * eps0;

    // Coupling matrix [C/m^2] (6 rows, 3 columns) // AlN piezoelectric tensor constants (e31 = e32 = -0.58, e33 = 1.55)
    expression Caln(6,3,{
        0,    0, -0.58,
        0,    0, -0.58,
        0,    0,  1.55,
        0,    0,  0,
        0,    0,  0,
        0,    0,  0
    });
    // Anisotropic elasticity matrix [Pa]. Ordering is [exx,eyy,ezz,gyz,gxz,gxy] (Voigt form).
    expression Hau(6,6, {
        201.6417e9, 169.6747e9, 169.6747e9,      0,      0,      0,
        169.6747e9, 201.6417e9, 169.6747e9,      0,      0,      0,
        169.6747e9, 169.6747e9, 201.6417e9,      0,      0,      0,
              0,        0,        0, 45.4398e9,      0,      0,
              0,        0,        0,      0, 45.4398e9,      0,
              0,        0,        0,      0,      0, 45.4398e9
    });
    expression Haln(6,6, {
        410.5e9, 148.5e9,  98.9e9,     0,        0,      0,
        148.5e9, 410.5e9,  98.9e9,     0,        0,      0,
         98.9e9,  98.9e9, 388.5e9,     0,        0,      0,
             0,       0,       0, 124.6e9,       0,      0,
             0,       0,       0,     0,    124.6e9,     0,
             0,       0,       0,     0,        0,   131e9
    });

    const double c11=silicon.values.at(0), c12=silicon.values.at(1), c44=silicon.values.at(2);
    expression Hsi(6,6, {
            c11, c12, c12, 0,   0,   0,
            c12, c11, c12, 0,   0,   0,
            c12, c12, c11, 0,   0,   0,
            0,   0,   0,   c44, 0,   0,
            0,   0,   0,   0,   c44, 0,
            0,   0,   0,   0,   0,   c44
        });

    // Short-circuited undamped piezoelectric eigenproblem.
    field w("h1xyz"), potential("h1");
    w.setorder(mecadomain,2);
    potential.setorder(aln,2);
    w.setconstraint(clamp);
    potential.setconstraint(plus);
    potential.setconstraint(ground);
    formulation modes;
    modes += integral(mecadomain,-rho*dtdt(dof(w))*tf(w));
    modes += integral(si,predefinedelasticity(dof(w),tf(w),Hsi));
    modes += integral(au,predefinedelasticity(dof(w),tf(w),Hau));
    modes += integral(aln,predefinedelasticity(dof(w),tf(w),Haln)
        -(Caln*grad(dof(potential)))*strain(tf(w))
        +(transpose(Caln)*strain(dof(w))-Kaln*grad(dof(potential)))*grad(tf(potential)));
    modes.generate();
    eigenvalue eig(modes.K(),modes.M());
    eig.compute(4,0.0);
    eig.printeigenfrequencies();
    const auto values=eig.geteigenvaluerealpart();
    const auto shapes=eig.geteigenvectorrealpart();
    const std::vector<double> center{20e-6,0,1e-6};
    double f0=0;
    for (size_t i=0;i<values.size();i++) {
        if (values[i]<=0) continue;
        w.setdata(mecadomain,shapes[i]);
        auto mid=expression(w).interpolate(mecadomain,center);
        if (std::abs(mid.at(2)) < 0.5*norm(w).max(mecadomain,4)[0]) continue;
        double f=std::sqrt(values[i])/pi2;
        if (f0==0 || f<f0) {
            f0=f;
            w.write(mecadomain,"output/mode.vtu",2);
            strain(w).at(0,0).write(mecadomain,"output/strain.vtu",2);
        }
    }
    if (!(f0>0)) throw std::runtime_error("No out-of-plane mode found");
    std::cout << std::setprecision(12) << "f0 = " << f0 << " Hz" << std::endl;
    if (mode=="modes") return 0;

    expression E=greenlagrangestrain(u);
    E.reuseit();
    std::vector<std::pair<std::string,double>> highOrder;
    for (std::size_t i=3;i<silicon.values.size();++i)
        highOrder.emplace_back(silicon.names[i].substr(1),silicon.values[i]);
    auto law=material(E,Hsi,highOrder);
    // Sparselizard adds prestress to H*E in the residual and geometric
    // stiffness. Supply S-H*E so that only the material tangent uses H.
    law.tangent.reuseit();
    expression offset=law.stress-law.tangent*E;
    offset.reuseit();
    std::ofstream csv("output/"+mode+".csv");
    csv.exceptions(std::ios::badbit|std::ios::failbit);
    csv << std::setprecision(16)
        << "Pin,Vin,f0,freq,kind,converged,iterations,update,residual,Az,phase_rad,Umax,Uxmax,Uymax,Uzmax,Zre,Zim,absZ,ZdB\n";
    bool failed=false;
    const std::vector<double> powers = mode=="smoke" ? std::vector<double>{10e-9}
        : std::vector<double>{50e-6,200e-6,500e-6,1e-3,2e-3,5e-3};
    std::vector<double> drivePowers=powers;
    if (const char* voltage=std::getenv("BEAM_MV")) {
        const double amplitude=std::stod(voltage)*1e-3;
        drivePowers={amplitude*amplitude/Zref};
    }
    for (double Pin : drivePowers) {
        if (const char* power=std::getenv("BEAM_NW"))
            if (std::lround(Pin*1e9)!=std::stol(power)) continue;
        double Vin=std::sqrt(Pin*Zref);
        vec previous;
        bool usePrevious=false;
        int span=mode=="smoke" ? 0 : 16;
        int first=-span, lastIndex=span;
        if (const char* index=std::getenv("BEAM_K")) {
            first=lastIndex=std::stoi(index);
            if (const char* end=std::getenv("BEAM_K_END")) lastIndex=std::stoi(end);
        }
        for (int k=first;k<=lastIndex;k++) {
            double fd=f0*(1+k/(4*Q));
            setfundamentalfrequency(fd);
            double omega=pi2*fd, beta=1/(Q*omega);
            formulation piezo;

            // Boundary condition - Use current Vin value
            piezo += Vp.harmonic(1) - 0; // DC component
            piezo += Vp.harmonic(2) - 0; // sin(wt) component
            piezo += Vp.harmonic(3) - Vin; // cos(wt) component - Use current Vin = Vcos(wt)
            piezo += Vp.harmonic(4) - 0; // sin(2wt) component
            piezo += Vp.harmonic(5) - 0; // cos(2wt) component

            // Inertia term:
            piezo += integral(mecadomain, -rho*dtdt(dof(u))*tf(u), 0, 0);
            piezo += integral(au,   predefinedelasticity(dof(u), tf(u), Hau),   0, 1); // Formulate anisotropic linear elasticity problem. If you want to consider geometric nonlinearity, you need to add arguments (see below).
            piezo += integral(si,   predefinedelasticity(dof(u), tf(u), Hsi),   0, 1);
            piezo += integral(aln,  predefinedelasticity(dof(u), tf(u), Haln) - ( Caln*grad(dof(v)) )*strain(tf(u)), 0, 1);
            piezo += integral(aln,  -( Kaln *grad(dof(v)) )*grad(tf(v)) + ( transpose(Caln)*strain(dof(u)) )*grad(tf(v)), 0, 1);
            piezo += integral(au,   beta*predefinedelasticity(dt(dof(u)), tf(u), Hau),   0, 0);  // = beta * -(H*strain(dt(dof(u))))*strain(tf(u))
            piezo += integral(si,   beta*predefinedelasticity(dt(dof(u)), tf(u), Hsi),   0, 0);
            piezo += integral(aln,  beta*predefinedelasticity(dt(dof(u)), tf(u), Haln),  0, 0);
            piezo += integral(au,   nHB, predefinedelasticity(dof(u), tf(u), u, Hau,   0.0), 0, 2); // Adding u as an argument takes geometric nonlinearity into account // prestress = 0.0
            piezo += integral(si,   nHB, predefinedelasticity(dof(u), tf(u), u, law.tangent, offset), 0, 2);
            piezo += integral(aln,  nHB, predefinedelasticity(dof(u), tf(u), u, Haln,  0.0) + piezoMechanical(u,v,Caln), 0, 2); // Define the mechanical equation in the AlN piezo region (including geometric nonlinearity)
            piezo += integral(aln,  nHB, - (Kaln * grad(dof(v))) * grad(tf(v)) + piezoElectrical(u,v,Caln), 0, 2); // Define the electrical equations in the piezo region (including geometric nonlinearity)

            auto setFields=[&](vec x) {
                u.setdata(mecadomain,x);
                v.setdata(elecdomain,x);
            };
            auto record=[&](vec x, std::string kind, bool ok, int it, double change, double residual) {
                csv << Pin << "," << Vin << "," << f0 << "," << fd << "," << kind << ","
                    << ok << "," << it << "," << change << "," << residual;
                if (!ok) {
                    csv << ",nan,nan,nan,nan,nan,nan,nan,nan,nan,nan" << std::endl;
                    return;
                }
                setFields(x);
                auto component=[&](int h) { return expression(u.comp(2).harmonic(h)).interpolate(si,center).at(0); };
                double c=component(3), s=component(2);
                csv << "," << std::hypot(c,s) << "," << std::atan2(-s,c);
                for (int j=-1;j<3;j++) {
                    field a=j<0 ? u : u.comp(j);
                    expression ac=a.harmonic(3), as=a.harmonic(2);
                    csv << "," << sqrt(ac*ac+as*as).max(mecadomain,5)[0];
                }
                std::complex<double> charge(x.getvalue(Qp.harmonic(3)),-x.getvalue(Qp.harmonic(2)));
                auto z=std::complex<double>(0,-Vin)/(omega*charge);
                csv << "," << z.real() << "," << z.imag() << "," << abs(z) << "," << 20*log10(abs(z)) << std::endl;
            };
            piezo.generate({0,1});
            vec x=solve(piezo.A(),piezo.b());
            record(x,"linear",true,1,0,0);
            if (mode=="linear") continue;
            if (usePrevious) x=previous;
            else if (k==-span) {
                if (const char* initial=std::getenv("BEAM_INITIAL")) x.load(initial);
            }
            setFields(x);
            double relaxation=0.7, last=1, change=1, residual=1;
            usePrevious=false;
            int it=0;
            while (it<maxiter) {
                ++it;
                piezo.generate({0,2});
                mat A=piezo.A();
                vec b=piezo.b();
                vec next=solve(A,b);
                change=(next-x).norm("infinity")/x.norm("infinity");
                residual=(b-A*x).norm()/b.norm();
                std::cout << fd << " Hz iteration " << it << " update " << change
                          << " residual " << residual << std::endl;
                if (!std::isfinite(change+residual)) break;
                if (change<relres_tol && residual<residual_tol) {
                    previous=x;
                    usePrevious=true;
                    break;
                }
                relaxation=std::clamp(relaxation*(change>last ? 0.5 : 1.1),0.05,0.8);
                last=change;
                x=(1-relaxation)*x+relaxation*next;
                setFields(x);
            }
            record(x,"nonlinear",usePrevious,it,change,residual);
            if (usePrevious && std::getenv("BEAM_SAVE")) {
                x.write("output/"+mode+"_"+std::to_string(std::lround(Pin*1e9))
                        +"nW_"+std::to_string(k)+".bin");
            }
            failed |= !usePrevious;
        }
    }
    return failed ? 2 : 0;
}
