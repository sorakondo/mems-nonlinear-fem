#ifndef SI_CIJ_NONLINEAR_H
#define SI_CIJ_NONLINEAR_H

#include <vector>
#include <string>
#include <cmath>
#include <algorithm>

// Structure to hold material properties
struct MaterialData {
    double M_EFF = 0.32;       // Effective mass (default value)
    double DEFP_UNI = 8.8;     // Uniaxial deformation potential in eV
    double DEFP_SH = 300.0;     // Shear deformation potential in eV
    
    bool hasValidMEff() const { return !std::isnan(M_EFF); }
    bool hasValidDefpUni() const { return !std::isnan(DEFP_UNI); }
    bool hasValidDefpSh() const { return !std::isnan(DEFP_SH); }
};

// Structure to hold elastic coefficients
struct ElasticCoefficients {
    std::vector<std::string> names;
    std::vector<double> values;
};

// Structure to hold the modified elastic coefficient matrix
struct ModifiedElasticMatrix {
    std::vector<std::vector<std::string>> matrix; // 6x6 matrix of string expressions
};

// Result structure for the main function
struct SiNonlinearResult {
    ElasticCoefficients coefficients;
    ModifiedElasticMatrix modifiedMatrix;
};

// Physical constants in SI units
namespace PhysicalConstants {
    const double k_B_SI = 1.38064852e-23;      // Boltzmann constant in J/K
    const double m0_SI = 9.10938356e-31;       // Electron mass in kg
    const double eV = 1.602176634e-19;         // eV to Joules conversion
    const double h_P_SI = 6.62607015e-34;      // Planck constant
    const double hbar_P_SI = 1.054571817e-34;  // Reduced Planck constant
}

// Function declarations
SiNonlinearResult Si_cij_mod_NL234_analytic_SI(double T, double n, const MaterialData& data);

// Helper function declarations
std::vector<double> elastic_coefficients_2nd_order_complete_NL(
    const std::vector<double>& param_vector_SI,
    const std::vector<double>& FDI_vector_NL,
    double N_range_i_SI,
    double T_K_range_i
);

std::vector<double> base_levels_Varshni_cij_T_0_SI_NL(double T_K_range_i);

std::vector<double> elastic_coefficients_2nd_order_changes_NL(
    const std::vector<double>& param_vector_SI,
    const std::vector<double>& FDI_vector_NL,
    double N_range_i_SI,
    double T_K_range_i
);

std::vector<double> elastic_coefficients_3rd_order_complete(
    const std::vector<double>& param_vector_SI,
    const std::vector<double>& FDI_vector_NL,
    double N_range_i_SI,
    double T_K_range_i
);

std::vector<double> elastic_coefficients_3rd_order_changes(
    const std::vector<double>& param_vector_SI,
    const std::vector<double>& FDI_vector_NL,
    double N_range_i_SI,
    double T_K_range_i
);

std::vector<double> elastic_coefficients_4th_order_complete(
    const std::vector<double>& param_vector_SI,
    const std::vector<double>& FDI_vector_NL,
    double N_range_i_SI,
    double T_K_range_i
);

std::vector<double> elastic_coefficients_4th_order_changes(
    const std::vector<double>& param_vector_SI,
    const std::vector<double>& FDI_vector_NL,
    double N_range_i_SI,
    double T_K_range_i
);

std::vector<double> Fermi_Dirac_Integral_derivatives_SI_NL(
    double m_eff0_SI,
    double N_range_i_SI,
    double T_K_range_i
);

#endif // SI_CIJ_NONLINEAR_H
