pkgname=atomsk-dwm
pkgver=0.1.0
pkgrel=1
pkgdesc="dwm X11 fallback session that follows the Atomsk Shell wallpaper"
url="https://github.com/kristyancarvalho/atomsk-dwm-fallback"
conflicts=('hyprism-dwm')
replaces=('hyprism-dwm')
arch=('x86_64')
license=('MIT')
depends=(
  libx11 libxinerama libxft freetype2
  xorg-server xorg-xsetroot xorg-xrdb xorg-xinput xorg-xset xorg-setxkbmap xorg-xrandr
  python python-pillow jq matugen inotify-tools imagemagick
  feh picom rofi rofi-emoji dunst libnotify i3lock-color xss-lock
  maim xclip xcolor redshift clipmenu kitty polkit-kde-agent
  ttf-jetbrains-mono-nerd brightnessctl wireplumber playerctl networkmanager
)
options=(!debug)
source=("https://dl.suckless.org/dwm/dwm-6.8.tar.gz")
sha256sums=('bcf540589ad174d4073f4efa658828411e2f5ba63196cfaf6b71363700f590b7')

prepare() {
  cd "$srcdir/dwm-6.8"
  local change
  for change in "$startdir"/dwm/patches/*.patch; do
    patch -Np1 -F0 -i "$change"
  done
  cp "$startdir/dwm/config.h" config.h
}

build() {
  make -C "$srcdir/dwm-6.8" X11INC=/usr/include/X11 X11LIB=/usr/lib/X11 FREETYPEINC=/usr/include/freetype2
}

package() {
  install -Dm755 "$srcdir/dwm-6.8/dwm" "$pkgdir/usr/bin/atomsk-dwm"
  install -Dm755 -t "$pkgdir/usr/bin" "$startdir"/bin/*
  install -Dm755 -t "$pkgdir/usr/lib/atomsk-dwm" "$startdir"/lib/*
  install -Dm644 -t "$pkgdir/usr/share/atomsk-dwm" "$startdir"/share/*
  install -Dm644 "$startdir/xsession/atomsk-dwm.desktop" "$pkgdir/usr/share/xsessions/atomsk-dwm.desktop"
  install -Dm644 "$startdir/LICENSE" "$pkgdir/usr/share/licenses/$pkgname/LICENSE"
  install -Dm644 "$srcdir/dwm-6.8/LICENSE" "$pkgdir/usr/share/licenses/$pkgname/LICENSE.dwm"
}
