{
    description = "c++ sfml development environment";
    inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    outputs = { self, ... } @ inputs:
    let
        supportedSystems = [ "x86_64-linux" ];
        forEachSupportedSystem =
        f: inputs.nixpkgs.lib.genAttrs supportedSystems (
            system: f {
                inherit system;
                pkgs = import inputs.nixpkgs { inherit system; };
            }
        );
    in {
        devShells = forEachSupportedSystem (
            { pkgs, system }: {
                default = pkgs.mkShell.override {

                } {
                    packages = with pkgs; [
                        clang-tools
                        cmake
                        sfml
                    ] ++ lib.optionals (!stdenv.hostPlatform.isDarwin) [ gdb ];
                };
            }
        );
    };
}
