# Окружение NixOS: ARM GCC, make, git и OpenOCD с патчем под AT32F413 (id 0x240)
{ pkgs ? import <nixpkgs> {} }:
let
  openocd-at32 = pkgs.openocd.overrideAttrs (oldAttrs: {
    postPatch = (oldAttrs.postPatch or "") + ''
      awk '/case 0x410:/ {
        count++
        if (count == 1) {
          print "case 0x240: /* AT32F413 */"
          print "  bank->size = 256 * 1024;"
          print "  max_flash_size_in_kb = 256;"
          print "  page_size = 2048;"
          print "  break;"
        } else if (count == 2) {
          print "case 0x240:"
          print "  device_str = \"AT32F413\";"
          print "  break;"
        }
      }
      { print }' src/flash/nor/stm32f1x.c > src/flash/nor/stm32f1x.c.tmp
      mv src/flash/nor/stm32f1x.c.tmp src/flash/nor/stm32f1x.c
    '';
  });
in
pkgs.mkShell {
  buildInputs = [
    openocd-at32
    pkgs.gcc-arm-embedded
    pkgs.gnumake
    pkgs.git
  ];
}
