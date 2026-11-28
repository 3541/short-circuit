let
  pkgs = import ./nix/nixpkgs.nix { };
in
pkgs.mkShellNoCC {
  nativeBuildInputs = with pkgs; [
    bazel_9
    buildifier
    lix
    llvmPackages_23.clang-tools
    niv
  ];
}
