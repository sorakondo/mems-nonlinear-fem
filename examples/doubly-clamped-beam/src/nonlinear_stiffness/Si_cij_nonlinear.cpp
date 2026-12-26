// Elastic constants of single-crystal silicon. Sources:
//   2nd order, temperature dependence of the host crystal (functional form):
//     Y. P. Varshni, Phys. Rev. B 2, 3952 (1970), doi:10.1103/PhysRevB.2.3952
//   3rd order, host crystal (experiment):
//     J. J. Hall, Phys. Rev. 161, 756 (1967), doi:10.1103/PhysRev.161.756
//   4th order, host crystal (DFT, Table II):
//     H. Chen et al., npj Comput. Mater. 6, 115 (2020),
//     doi:10.1038/s41524-020-00382-8, arXiv:2002.06020
//   Free-carrier corrections:
//     K. Moskovtsev and M. I. Dykman, Phys. Rev. B 95, 085426 (2017),
//     doi:10.1103/PhysRevB.95.085426, arXiv:1611.09912
#include "Si_cij_nonlinear.h"
#include <array>
#include <stdexcept>

using namespace PhysicalConstants;

std::string replace_all(std::string str, const std::string& from, const std::string& to) {
    size_t start_pos = 0;
    while((start_pos = str.find(from, start_pos)) != std::string::npos) {
        str.replace(start_pos, from.length(), to);
        start_pos += to.length();
    }
    return str;
}

// Main function: Si_cij_mod_NL234_analytic_SI
SiNonlinearResult Si_cij_mod_NL234_analytic_SI(double T, double n, const MaterialData& data) {
    SiNonlinearResult result;
    
    // Convert temperature to Kelvin and concentration to SI units
    double T_K_range_i = T + 273.15;
    double N_range_i_SI = n * 1e6;
    
    if (!std::isfinite(T_K_range_i) || T_K_range_i <= 0.0 ||
        !std::isfinite(N_range_i_SI) || N_range_i_SI < 0.0)
        throw std::invalid_argument("Si requires temperature above absolute zero and nonnegative electron density");

    // Extract material parameters with default values
    double m_eff_n = data.hasValidMEff() ? data.M_EFF : 0.32;
    double Xi_u_n = data.hasValidDefpUni() ? data.DEFP_UNI : 8.8;
    double Xi_sh_n = data.hasValidDefpSh() ? data.DEFP_SH : 300.0;
    
    // Convert to SI units
    double m_eff0_SI = m_eff_n * m0_SI;     // Effective mass in kg
    double Xi_u_SI = Xi_u_n * eV;           // Uniaxial deformation potential in Joules
    double Xi_s2_SI = -Xi_sh_n * eV;        // Shear deformation potential in Joules
    
    // Parameter vector for calculations
    std::vector<double> param_vector_SI = {m_eff0_SI, Xi_u_SI, Xi_s2_SI};
    
    // Calculate Fermi-Dirac integrals and derivatives
    std::vector<double> FDI_vector_NL = Fermi_Dirac_Integral_derivatives_SI_NL(
        m_eff0_SI, N_range_i_SI, T_K_range_i
    );
    
    // Initialize coefficient lists
    std::vector<std::string> clist_string;
    std::vector<double> clist;
    
    // Calculate 2nd order elastic coefficients
    std::vector<double> c2nd = elastic_coefficients_2nd_order_complete_NL(
        param_vector_SI, FDI_vector_NL, N_range_i_SI, T_K_range_i
    );
    clist.insert(clist.end(), c2nd.begin(), c2nd.end());
    clist_string.insert(clist_string.end(), {"c11", "c12", "c44"});
    
    // Calculate 3rd order elastic coefficients
    std::vector<double> c3rd = elastic_coefficients_3rd_order_complete(
        param_vector_SI, FDI_vector_NL, N_range_i_SI, T_K_range_i
    );
    clist.insert(clist.end(), c3rd.begin(), c3rd.end());
    clist_string.insert(clist_string.end(), 
        {"c111", "c112", "c123", "c144", "c155", "c456"}
    );
    
    // Calculate 4th order elastic coefficients
    std::vector<double> c4th = elastic_coefficients_4th_order_complete(
        param_vector_SI, FDI_vector_NL, N_range_i_SI, T_K_range_i
    );
    clist.insert(clist.end(), c4th.begin(), c4th.end());
    clist_string.insert(clist_string.end(),
        {"c1111", "c1112", "c1122", "c1123", "c1144", "c1155", 
         "c1255", "c1266", "c1456", "c4444", "c4455"}
    );
    
    // Store coefficients in result
    result.coefficients.names = clist_string;
    result.coefficients.values = clist;
    
    // Create the modified elastic coefficient matrix (6x6)
    result.modifiedMatrix.matrix.resize(6, std::vector<std::string>(6));
    
    // Define the symbolic expressions for the modified matrix (from MATLAB code)
    result.modifiedMatrix.matrix[0][0] = "c11 + c111*n1 + (c1122*(2*n2^2 + 2*n3^2))/4 + (c1111*n1^2)/2 + (c1144*n4^2)/2 + (c112*(2*n2 + 2*n3))/2 + (c1155*(n5^2 + n6^2))/2 + c1112*n1*(n2 + n3) + c1123*n2*n3";
    result.modifiedMatrix.matrix[0][1] = "c12 + c123*n3 + (c1112*(3*n1^2 + 3*n2^2))/6 + (c1266*n6^2)/4 + (c112*(2*n1 + 2*n2))/2 + (c1255*(n4^2 + n5^2))/2 + c1122*n1*n2 + (c1123*n1*n3)/2 + (c1123*n2*n3)/2 + (c1123*n3*(n1 + n2 + n3))/2";
    result.modifiedMatrix.matrix[0][2] = "c12 + c123*n2 + (c1112*(3*n1^2 + 3*n3^2))/6 + (c1266*n5^2)/4 + (c112*(2*n1 + 2*n3))/2 + (c1255*(n4^2 + n6^2))/2 + c1122*n1*n3 + (c1123*n1*n2)/2 + (c1123*n2*n3)/2 + (c1123*n2*(n1 + n2 + n3))/2";
    result.modifiedMatrix.matrix[0][3] = "c144*n4 + (c1255*(2*n2*n4 + 2*n3*n4))/2 + c1144*n1*n4 + c1456*n5*n6";
    result.modifiedMatrix.matrix[0][4] = "c155*n5 + c1155*n1*n5 + c1255*n2*n5 + (c1266*n3*n5)/2 + c1456*n4*n6";
    result.modifiedMatrix.matrix[0][5] = "c155*n6 + c1155*n1*n6 + c1255*n3*n6 + (c1266*n2*n6)/2 + c1456*n4*n5";
    
    result.modifiedMatrix.matrix[1][0] = "c12 + c123*n3 + (c1112*(3*n1^2 + 3*n2^2))/6 + (c1266*n6^2)/4 + (c112*(2*n1 + 2*n2))/2 + (c1255*(n4^2 + n5^2))/2 + c1122*n1*n2 + (c1123*n1*n3)/2 + (c1123*n2*n3)/2 + (c1123*n3*(n1 + n2 + n3))/2";
    result.modifiedMatrix.matrix[1][1] = "c11 + c111*n2 + (c1122*(2*n1^2 + 2*n3^2))/4 + (c1111*n2^2)/2 + (c1144*n5^2)/2 + (c112*(2*n1 + 2*n3))/2 + (c1155*(n4^2 + n6^2))/2 + c1112*n2*(n1 + n3) + c1123*n1*n3";
    result.modifiedMatrix.matrix[1][2] = "c12 + c123*n1 + (c1112*(3*n2^2 + 3*n3^2))/6 + (c1266*n4^2)/4 + (c112*(2*n2 + 2*n3))/2 + (c1255*(n5^2 + n6^2))/2 + (c1123*n1*n2)/2 + c1122*n2*n3 + (c1123*n1*n3)/2 + (c1123*n1*(n1 + n2 + n3))/2";
    result.modifiedMatrix.matrix[1][3] = "c155*n4 + c1155*n2*n4 + c1255*n1*n4 + (c1266*n3*n4)/2 + c1456*n5*n6";
    result.modifiedMatrix.matrix[1][4] = "c144*n5 + (c1255*(2*n1*n5 + 2*n3*n5))/2 + c1144*n2*n5 + c1456*n4*n6";
    result.modifiedMatrix.matrix[1][5] = "c155*n6 + c1155*n2*n6 + c1255*n3*n6 + (c1266*n1*n6)/2 + c1456*n4*n5";
    
    result.modifiedMatrix.matrix[2][0] = "c12 + c123*n2 + (c1112*(3*n1^2 + 3*n3^2))/6 + (c1266*n5^2)/4 + (c112*(2*n1 + 2*n3))/2 + (c1255*(n4^2 + n6^2))/2 + c1122*n1*n3 + (c1123*n1*n2)/2 + (c1123*n2*n3)/2 + (c1123*n2*(n1 + n2 + n3))/2";
    result.modifiedMatrix.matrix[2][1] = "c12 + c123*n1 + (c1112*(3*n2^2 + 3*n3^2))/6 + (c1266*n4^2)/4 + (c112*(2*n2 + 2*n3))/2 + (c1255*(n5^2 + n6^2))/2 + (c1123*n1*n2)/2 + c1122*n2*n3 + (c1123*n1*n3)/2 + (c1123*n1*(n1 + n2 + n3))/2";
    result.modifiedMatrix.matrix[2][2] = "c11 + c111*n3 + (c1122*(2*n1^2 + 2*n2^2))/4 + (c1111*n3^2)/2 + (c1144*n6^2)/2 + (c112*(2*n1 + 2*n2))/2 + (c1155*(n4^2 + n5^2))/2 + c1112*n3*(n1 + n2) + c1123*n1*n2";
    result.modifiedMatrix.matrix[2][3] = "c155*n4 + c1155*n3*n4 + c1255*n1*n4 + (c1266*n2*n4)/2 + c1456*n5*n6";
    result.modifiedMatrix.matrix[2][4] = "c155*n5 + c1155*n3*n5 + c1255*n2*n5 + (c1266*n1*n5)/2 + c1456*n4*n6";
    result.modifiedMatrix.matrix[2][5] = "c144*n6 + (c1255*(2*n1*n6 + 2*n2*n6))/2 + c1144*n3*n6 + c1456*n4*n5";
    
    result.modifiedMatrix.matrix[3][0] = "c144*n4 + (c1255*(2*n2*n4 + 2*n3*n4))/2 + c1144*n1*n4 + c1456*n5*n6";
    result.modifiedMatrix.matrix[3][1] = "c155*n4 + c1155*n2*n4 + c1255*n1*n4 + (c1266*n3*n4)/2 + c1456*n5*n6";
    result.modifiedMatrix.matrix[3][2] = "c155*n4 + c1155*n3*n4 + c1255*n1*n4 + (c1266*n2*n4)/2 + c1456*n5*n6";
    result.modifiedMatrix.matrix[3][3] = "c44 + c144*n1 + (c1155*(2*n2^2 + 2*n3^2))/4 + (c4455*(2*n5^2 + 2*n6^2))/4 + (c1144*n1^2)/2 + (c4444*n4^2)/2 + (c1255*(2*n1*n2 + 2*n1*n3))/2 + c155*(n2 + n3) + (c1266*n2*n3)/2";
    result.modifiedMatrix.matrix[3][4] = "c456*n6 + c4455*n4*n5 + c1456*n6*(n1 + n2 + n3)";
    result.modifiedMatrix.matrix[3][5] = "c456*n5 + c4455*n4*n6 + c1456*n5*(n1 + n2 + n3)";
    
    result.modifiedMatrix.matrix[4][0] = "c155*n5 + c1155*n1*n5 + c1255*n2*n5 + (c1266*n3*n5)/2 + c1456*n4*n6";
    result.modifiedMatrix.matrix[4][1] = "c144*n5 + (c1255*(2*n1*n5 + 2*n3*n5))/2 + c1144*n2*n5 + c1456*n4*n6";
    result.modifiedMatrix.matrix[4][2] = "c155*n5 + c1155*n3*n5 + c1255*n2*n5 + (c1266*n1*n5)/2 + c1456*n4*n6";
    result.modifiedMatrix.matrix[4][3] = "c456*n6 + c4455*n4*n5 + c1456*n6*(n1 + n2 + n3)";
    result.modifiedMatrix.matrix[4][4] = "c44 + c144*n2 + (c1155*(2*n1^2 + 2*n3^2))/4 + (c4455*(2*n4^2 + 2*n6^2))/4 + (c1144*n2^2)/2 + (c4444*n5^2)/2 + (c1255*(2*n1*n2 + 2*n2*n3))/2 + c155*(n1 + n3) + (c1266*n1*n3)/2";
    result.modifiedMatrix.matrix[4][5] = "c456*n4 + c4455*n5*n6 + c1456*n4*(n1 + n2 + n3)";
    
    result.modifiedMatrix.matrix[5][0] = "c155*n6 + c1155*n1*n6 + c1255*n3*n6 + (c1266*n2*n6)/2 + c1456*n4*n5";
    result.modifiedMatrix.matrix[5][1] = "c155*n6 + c1155*n2*n6 + c1255*n3*n6 + (c1266*n1*n6)/2 + c1456*n4*n5";
    result.modifiedMatrix.matrix[5][2] = "c144*n6 + (c1255*(2*n1*n6 + 2*n2*n6))/2 + c1144*n3*n6 + c1456*n4*n5";
    result.modifiedMatrix.matrix[5][3] = "c456*n5 + c4455*n4*n6 + c1456*n5*(n1 + n2 + n3)";
    result.modifiedMatrix.matrix[5][4] = "c456*n4 + c4455*n5*n6 + c1456*n4*(n1 + n2 + n3)";
    result.modifiedMatrix.matrix[5][5] = "c44 + c144*n3 + (c1155*(2*n1^2 + 2*n2^2))/4 + (c4455*(2*n4^2 + 2*n5^2))/4 + (c1144*n3^2)/2 + (c4444*n6^2)/2 + (c1255*(2*n1*n3 + 2*n2*n3))/2 + c155*(n1 + n2) + (c1266*n1*n2)/2";
    
    // Replace symbolic variables with solid.eel expressions
    for (int i = 0; i < 6; ++i) {
        for (int j = 0; j < 6; ++j) {
            result.modifiedMatrix.matrix[i][j] = replace_all(result.modifiedMatrix.matrix[i][j], "n1", "solid.eel11");
            result.modifiedMatrix.matrix[i][j] = replace_all(result.modifiedMatrix.matrix[i][j], "n2", "solid.eel22");
            result.modifiedMatrix.matrix[i][j] = replace_all(result.modifiedMatrix.matrix[i][j], "n3", "solid.eel33");
            result.modifiedMatrix.matrix[i][j] = replace_all(result.modifiedMatrix.matrix[i][j], "n4", "solid.eel23");
            result.modifiedMatrix.matrix[i][j] = replace_all(result.modifiedMatrix.matrix[i][j], "n5", "solid.eel13");
            result.modifiedMatrix.matrix[i][j] = replace_all(result.modifiedMatrix.matrix[i][j], "n6", "solid.eel12");
        }
    }
    
    return result;
}

// Implementation of 2nd order elastic coefficients functions
std::vector<double> elastic_coefficients_2nd_order_complete_NL(
    const std::vector<double>& param_vector_SI,
    const std::vector<double>& FDI_vector_NL,
    double N_range_i_SI,
    double T_K_range_i
) {
    // Calculate base (intrinsic) levels using Varshni equation
    std::vector<double> base_levels = base_levels_Varshni_cij_T_0_SI_NL(T_K_range_i);
    
    // Calculate 2nd order changes due to temperature and doping
    std::vector<double> changes = elastic_coefficients_2nd_order_changes_NL(
        param_vector_SI, FDI_vector_NL, N_range_i_SI, T_K_range_i
    );
    
    // Complete stiffnesses = base + changes
    std::vector<double> result(3);
    for (int i = 0; i < 3; ++i) {
        result[i] = base_levels[i] + changes[i];
    }
    
    return result;
}

std::vector<double> base_levels_Varshni_cij_T_0_SI_NL(double T_K_range_i) {
    std::vector<double> result(3);
    
    // c11 calculation (revised Varshni parameters)
    double cij_0 = 16.7605;
    double s = 0.532972;
    double t = 407.0;
    result[0] = (cij_0 - s/(std::exp(t/T_K_range_i) - 1.0))/10.0 * 1e11;
    
    // c12 calculation
    cij_0 = 6.50079;  // Varshni original, 1970
    s = 0.231036;
    t = 334.8;
    result[1] = (cij_0 - s/(std::exp(t/T_K_range_i) - 1.0))/10.0 * 1e11;
    
    // c44 calculation
    cij_0 = 8.022;
    s = 0.36;
    t = 530.0;
    result[2] = (cij_0 - s/(std::exp(t/T_K_range_i) - 1.0))/10.0 * 1e11;
    
    return result;
}

std::vector<double> elastic_coefficients_2nd_order_changes_NL(
    const std::vector<double>& param_vector_SI,
    const std::vector<double>& FDI_vector_NL,
    double N_range_i_SI,
    double T_K_range_i
) {
    // Extract parameters
    double Xi_u_SI = param_vector_SI[1];    // Uniaxial deformation potential
    double Xi_s2_SI = param_vector_SI[2];   // Shear deformation potential
    
    // Extract Fermi-Dirac integrals
    double F12 = FDI_vector_NL[0];        // F_1/2
    double F12_d1 = FDI_vector_NL[1];     // First derivative
    
    double T_erg = T_K_range_i * k_B_SI;  // k*T product
    
    std::vector<double> result(3);
    
    // 2nd order changes
    result[0] = -2.0 * N_range_i_SI * Xi_u_SI * Xi_u_SI * F12_d1 / (9.0 * F12 * T_erg);  // dc11
    result[1] = -result[0] / 2.0;                                                          // dc12
    result[2] = N_range_i_SI * Xi_s2_SI / 6.0;                                            // dc44
    
    return result;
}

// Implementation of 3rd order elastic coefficients functions
std::vector<double> elastic_coefficients_3rd_order_complete(
    const std::vector<double>& param_vector_SI,
    const std::vector<double>& FDI_vector_NL,
    double N_range_i_SI,
    double T_K_range_i
) {
    // Intrinsic (pure) baseline elastic coefficients from Hall, 1967
    std::vector<double> c_intrinsic = {
        -795e9,   // c111_0
        -445e9,   // c112_0
        -75e9,    // c123_0
        15e9,     // c144_0
        -310e9,   // c155_0
        -86e9     // c456_0
    };
    
    // Calculate 3rd order changes
    std::vector<double> changes = elastic_coefficients_3rd_order_changes(
        param_vector_SI, FDI_vector_NL, N_range_i_SI, T_K_range_i
    );
    
    // Complete coefficients = intrinsic + changes
    std::vector<double> result(6);
    for (int i = 0; i < 6; ++i) {
        result[i] = c_intrinsic[i] + changes[i];
    }
    
    return result;
}

std::vector<double> elastic_coefficients_3rd_order_changes(
    const std::vector<double>& param_vector_SI,
    const std::vector<double>& FDI_vector_NL,
    double N_range_i_SI,
    double T_K_range_i
) {
    // Extract parameters
    double Xi_u_SI = param_vector_SI[1];
    double Xi_s2_SI = param_vector_SI[2];
    
    // Extract Fermi-Dirac integrals and derivatives
    double F12 = FDI_vector_NL[0];
    double F12_d1 = FDI_vector_NL[1];
    double F12_d2 = FDI_vector_NL[2];
    
    double N = N_range_i_SI;
    double T_erg = T_K_range_i * k_B_SI;
    
    std::vector<double> result(6);
    
    // 3rd order changes
    result[0] = 2.0 * N * Xi_u_SI * Xi_u_SI * Xi_u_SI * F12_d2 / (27.0 * F12 * T_erg * T_erg);  // dc111
    result[1] = -result[0] / 2.0;  // dc112, from the centered third moment in Eq. (A1)
    result[2] = result[0];         // dc123
    result[3] = -N * Xi_u_SI * Xi_s2_SI * F12_d1 / (9.0 * F12 * T_erg);  // dc144
    result[4] = -result[3] / 2.0;  // dc155
    result[5] = 0.0;               // dc456
    
    return result;
}

// Implementation of 4th order elastic coefficients functions
std::vector<double> elastic_coefficients_4th_order_complete(
    const std::vector<double>& param_vector_SI,
    const std::vector<double>& FDI_vector_NL,
    double N_range_i_SI,
    double T_K_range_i
) {
    // Intrinsic 4th order elastic coefficients from Hao Chen, 2020
    std::vector<double> c_intrinsic = {
        612.74e9,   // c1111_0
        2400.94e9,  // c1112_0
        1275.11e9,  // c1122_0
        1053.03e9,  // c1123_0
        5070.79e9,  // c1144_0
        4049.80e9,  // c1155_0
        -2728.12e9, // c1255_0
        -513.56e9,  // c1266_0
        65.5e9,     // c1456_0
        -2553.1e9,  // c4444_0
        -576.86e9   // c4455_0
    };
    
    // Calculate 4th order changes
    std::vector<double> changes = elastic_coefficients_4th_order_changes(
        param_vector_SI, FDI_vector_NL, N_range_i_SI, T_K_range_i
    );
    
    // Complete coefficients = intrinsic + changes
    std::vector<double> result(11);
    for (int i = 0; i < 11; ++i) {
        result[i] = c_intrinsic[i] + changes[i];
    }
    
    return result;
}

std::vector<double> elastic_coefficients_4th_order_changes(
    const std::vector<double>& param_vector_SI,
    const std::vector<double>& FDI_vector_NL,
    double N_range_i_SI,
    double T_K_range_i
) {
    // Extract parameters
    double Xi_u_SI = param_vector_SI[1];
    double Xi_s2_SI = param_vector_SI[2];
    
    // Extract Fermi-Dirac integrals and derivatives
    double F12 = FDI_vector_NL[0];
    double F12_d1 = FDI_vector_NL[1];
    double F12_d2 = FDI_vector_NL[2];
    double F12_d3 = FDI_vector_NL[3];
    
    double N = N_range_i_SI;
    double T_erg = T_K_range_i * k_B_SI;
    
    std::vector<double> result(11);
    
    // Moskovtsev and Dykman (2017), Table I, in engineering Voigt notation.
    result[0] = -2.0 * N * Xi_u_SI * Xi_u_SI * Xi_u_SI * Xi_u_SI / (27.0 * F12 * T_erg * T_erg * T_erg) 
                * (F12_d3 - 2.0 * F12_d2 * F12_d2 / F12_d1);  // dc1111
    result[1] = -result[0] / 2.0;  // dc1112
    result[2] = result[0] / 2.0;   // dc1122
    result[3] = 0.0;               // dc1123
    result[4] = N * Xi_u_SI * Xi_u_SI * Xi_s2_SI * F12_d2 / (27.0 * F12 * T_erg * T_erg);  // dc1144
    result[5] = -result[4] / 2.0;  // dc1155
    result[6] = -result[4] / 2.0;  // dc1255
    result[7] = result[4];         // dc1266
    result[8] = 0.0;               // dc1456
    result[9] = -N * Xi_s2_SI * Xi_s2_SI * F12_d1 / (6.0 * F12 * T_erg);  // dc4444
    result[10] = N * Xi_s2_SI * Xi_s2_SI * F12_d1 / (36.0 * F12 * T_erg);  // dc4455
    
    return result;
}

namespace {
using Integrals = std::array<double, 4>;

Integrals fermiIntegrals(double eta) {
    if (eta >= 100.0) {
        // Sommerfeld expansion and its derivatives. Integrating the third
        // derivative of the occupation here would cancel large terms.
        const double pi2 = std::pow(std::acos(-1.0), 2);
        const Integrals coefficients{2.0/3.0, pi2/12.0,
                                     7.0*pi2*pi2/960.0, 31.0*pi2*pi2*pi2/4608.0};
        Integrals sums{};
        for (std::size_t i = 0; i < coefficients.size(); ++i) {
            double exponent = 1.5 - 2.0*i;
            double term = coefficients[i] * std::pow(eta, exponent);
            for (double& sum : sums) {
                sum += term;
                term *= exponent / eta;
                exponent -= 1.0;
            }
        }
        return sums;
    }
    // Substitute y = u² to remove the endpoint square root. Outside
    // eta ± 42 the occupation is saturated or exponentially small.
    const double lower = std::sqrt(std::max(0.0, eta - 42.0));
    const double upper = std::sqrt(eta + 42.0);
    constexpr int panels = 2048;
    const double step = (upper - lower) / panels;
    Integrals sums{};
    for (int i = 0; i <= panels; ++i) {
        const double u = lower + i * step;
        const double e = std::exp(u * u - eta);
        const double f = 1.0 / (1.0 + e);
        const double df = e * f * f;
        const double weight = (i == 0 || i == panels) ? 1.0 : (i % 2 ? 4.0 : 2.0);
        const double measure = weight * 2.0 * u * u;
        sums[0] += measure * f;
        sums[1] += measure * df;
        sums[2] += measure * df * (1.0 - 2.0 * f);
        sums[3] += measure * df * (1.0 - 6.0 * df);
    }
    for (double& sum : sums) sum *= step / 3.0;
    sums[0] += 2.0 * lower * lower * lower / 3.0;
    return sums;
}
}

std::vector<double> Fermi_Dirac_Integral_derivatives_SI_NL(
    double mass, double density, double temperature
) {
    // F is unnormalized. The density of states includes two spin states
    // and six equivalent valleys, with mass specified for one valley.
    const double pi = std::acos(-1.0);
    const double densityScale = 24.0 / std::sqrt(pi) *
        std::pow(2.0 * pi * mass * k_B_SI * temperature / (h_P_SI * h_P_SI), 1.5);
    const double target = density / densityScale;
    if (density == 0.0) return {1.0, 1.0, 1.0, 1.0};
    if (!std::isfinite(target) || !std::isfinite(densityScale) || densityScale <= 0.0)
        throw std::invalid_argument("Si inputs exceed the numerical range of the carrier model");

    // Below this density the Boltzmann limit gives all derivative ratios
    // to machine precision. Return normalized values in every branch.
    constexpr double diluteEta = -38.0;
    if (target <= std::sqrt(pi) / 2.0 * std::exp(diluteEta))
        return {1.0, 1.0, 1.0, 1.0};

    double lower = diluteEta;
    double upper = std::max(1.0, std::pow(target, 2.0 / 3.0) * 2.0);
    if (upper > 1e7)
        throw std::invalid_argument("Si inputs exceed the numerical range of the carrier model");
    for (int i = 0; i < 60; ++i) {
        const double mid = (lower + upper) / 2.0;
        if (fermiIntegrals(mid)[0] < target) lower = mid;
        else upper = mid;
    }
    const auto f = fermiIntegrals((lower + upper) / 2.0);
    return {1.0, f[1]/f[0], f[2]/f[0], f[3]/f[0]};
}
