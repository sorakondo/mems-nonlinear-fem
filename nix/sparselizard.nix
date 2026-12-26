{ lib, stdenv, fetchFromGitHub, cmake, patchelf, petsc, slepc, gmsh, openblas }:
let
  # Use the exact dependencies from PETSc's scope (MPI, BLAS and integer ABI).
  deps = petsc.petscPackages;
  mpi = deps.mpi;
  metis = deps.metis;
  mumps = deps.mumps;
  blas = deps.blas;
  pathFlag = name: package: "-D${name}_INCLUDE_PATH=${lib.getDev package}/include";
  libFlag = name: package: file: "-D${name}_LIBRARIES=${lib.getLib package}/lib/${file}.so";
in
stdenv.mkDerivation {
  pname = "sparselizard";
  version = "unstable-2026-08-07";
  src = fetchFromGitHub {
    owner = "halbux";
    repo = "sparselizard";
    rev = "e536ff15905556400909b47c4ff3df405e288b44";
    hash = "sha256-WBnmMGuxTYYtzyZM7PJedM9Jwjvj58BqP0YWl38yuZ8=";
  };
  nativeBuildInputs = [ cmake patchelf ];
  propagatedBuildInputs = [ petsc slepc mpi ];
  buildInputs = [ gmsh metis mumps blas openblas ];
  cmakeFlags = [
    "-DCMAKE_POLICY_VERSION_MINIMUM=3.5"
    (pathFlag "BLAS" openblas)
    (libFlag "BLAS" blas "libblas")
    (pathFlag "METIS" metis)
    (libFlag "METIS" metis "libmetis")
    (pathFlag "MUMPS" mumps)
    (libFlag "MUMPS" mumps "libcmumps")
    (pathFlag "PETSC" petsc)
    "-DPETSCCONF_INCLUDE_PATH=${lib.getDev petsc}/include"
    (libFlag "PETSC" petsc "libpetsc")
    (pathFlag "SLEPC" slepc)
    (libFlag "SLEPC" slepc "libslepc")
    (pathFlag "GMSH" gmsh)
    (libFlag "GMSH" gmsh "libgmsh")
    (pathFlag "MPI" mpi)
    (libFlag "MPI" mpi "libmpi")
  ];
  # Keep upstream's official example available without vendoring its source here.
  postInstall = ''
    mkdir -p $out/share/sparselizard/default $out/lib/cmake/Sparselizard
    cp ../simulations/default/{main.cpp,disk.geo,disk.msh} $out/share/sparselizard/default/
    cp simulations/default/default $out/share/sparselizard/default/
    # This is an upstream build-tree executable, rather than an install target.
    # Replace its temporary build RPATH before the Nix reference check.
    example=$out/share/sparselizard/default/default
    patchelf --set-rpath "$(patchelf --print-rpath "$example" | sed "s|$PWD|$out/lib|g")" "$example"
    cat > $out/lib/cmake/Sparselizard/SparselizardConfig.cmake <<CMAKE
    include(CMakeFindDependencyMacro)
    find_dependency(OpenMP COMPONENTS CXX)
    add_library(Sparselizard::sparselizard SHARED IMPORTED)
    set_target_properties(Sparselizard::sparselizard PROPERTIES
      IMPORTED_LOCATION "$out/lib/libsparselizard.so"
      INTERFACE_INCLUDE_DIRECTORIES "$out/include/sparselizard;${lib.getDev petsc}/include;${lib.getDev slepc}/include;${lib.getDev mpi}/include"
      INTERFACE_LINK_LIBRARIES "OpenMP::OpenMP_CXX;${lib.getLib petsc}/lib/libpetsc.so;${lib.getLib slepc}/lib/libslepc.so;${lib.getLib mpi}/lib/libmpi.so")
    set(SPARSELIZARD_EXAMPLE_DIR "$out/share/sparselizard/default")
    CMAKE
  '';
  enableParallelBuilding = true;
  meta = {
    description = "C++ finite element multiphysics library";
    homepage = "https://www.sparselizard.org/";
    license = lib.licenses.gpl2Plus;
    platforms = [ "x86_64-linux" ];
  };
}
