pkgname=notepad2-linux
pkgver=0.2.1
pkgrel=1
pkgdesc='Lightweight single-document text editor based on Notepad2'
arch=('x86_64')
url='https://www.flos-freeware.ch/notepad2.html'
license=('BSD-3-Clause')
depends=('glibc' 'gcc-libs' 'qt5-base' 'qscintilla-qt5')
source=("$pkgname-$pkgver.tar.gz")
sha256sums=('2a8cdc7c249068db3d48eaa37924fc65588d502ca4a19328aaed01e31268e516')

build() {
  cd "$srcdir/$pkgname-$pkgver"
  qmake-qt5 notepad2.pro PREFIX=/usr
  make
}

check() {
  cd "$srcdir/$pkgname-$pkgver"
  export QT_QPA_PLATFORM=offscreen
  export XDG_CONFIG_HOME="$srcdir/test-config"
  printf '\357\273\277def greet():\r\n    return "Tere, maailm!"\r\n' > smoke.py
  printf '\377\376h\000i\000\r\000\n\000' > smoke-utf16.txt
  for input in smoke.py smoke-utf16.txt; do
    timeout 15 ./notepad2-linux --round-trip "$input.copy" "$input"
    cmp "$input" "$input.copy"
  done
  timeout 15 ./notepad2-linux --render-preview smoke.png smoke.py
  test -s smoke.png
}

package() {
  cd "$srcdir/$pkgname-$pkgver"
  make INSTALL_ROOT="$pkgdir" install
}
