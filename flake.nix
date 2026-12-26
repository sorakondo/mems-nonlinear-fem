{
  description = "Nonlinear FEM seminar samples (sparselizard)";
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";

  outputs =
    { self, nixpkgs }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };
      python = pkgs.python312;
      femPython = python.withPackages (
        ps: [
          ps.pytest
          ps.gmsh
          ps.numpy
          ps.scipy
          ps.meshio
          ps.matplotlib
        ]
      );
      sparselizard = pkgs.callPackage ./nix/sparselizard.nix { };
    in
    {
      packages.${system}.sparselizard = sparselizard;
      devShells.${system} = {
        fem = pkgs.mkShell {
          MEMS_SPARSELIZARD_STORE = "${sparselizard}";
          MEMS_NIXPKGS_REV = nixpkgs.rev;
          packages = [
            femPython
            sparselizard
            pkgs.gmsh
            pkgs.pkg-config
            pkgs.gfortran
            pkgs.petsc.petscPackages.mpi
            pkgs.cmake
            pkgs.ninja
            pkgs.stdenv.cc
          ];
          PYTHONNOUSERSITE = "1";
        };
        default = self.devShells.${system}.fem;
      };
    };
}
