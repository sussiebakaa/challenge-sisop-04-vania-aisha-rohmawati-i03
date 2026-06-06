// kernel.c
void main() {
  // TODO 5: Ganti string dengan "Selamat telah menamatkan modul 4 :)"
  char* str = "Selamat telah menamatkan modul 4 :)";
  int i = 0;

  for (i = 0; i < 35 ; i++) {
    char warna = 0x5;
    putInMemory(0xB000, 0x8000 + i * 2, str[i]);
    putInMemory(0xB000, 0x8001 + i * 2, warna);
  }

  while (1);
}
