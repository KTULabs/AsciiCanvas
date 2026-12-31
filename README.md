# AsciiTuval — ASCII Şekil ve Çizim Editörü

Modern C++20 ile geliştirilmiş, harici bağımlılığı olmayan katmanlı komut satırı ASCII çizim editörü (**Proje 5 — Z1–Z6, E2, E5**).

> **Not:** Kodda `canvas` ad uzayı kullanılmıştır; kullanıcı komutları ve çıktı/hata mesajları ASCII Türkçe olarak tutulmuştur.

## Ekip Üyeleri
- 467857

## Mimari ve Sınıf Diyagramı

Sistem dört sade katmandan oluşur:
1. **Temel tipler ve ızgara:** `Point`, `Canvas`, `CommandError`
2. **Özel veri yapısı:** `Stack<T>` (`std::unique_ptr<Node>` zinciri, iteratif yıkıcı, `const_iterator`)
3. **Çokbiçimli şekil hiyerarşisi:** Soyut `Shape` ve `Rectangle`, `Circle`, `Line`, `Text`
4. **Belge ve etkileşim:** `Document` (Rule of 5), `CommandParser`, `Editor`

![AsciiCanvas UML Sınıf Diyagramı](docs/class-diagram.png)

## Derleme ve Test

**Gereksinimler:** C++20 derleyici (`g++ 11+`, `clang++ 14+` veya MSVC 2022) ve CMake `3.20+`.

### Linux / macOS
```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/ascii_tuval
```

### Sanitizer (ASan + UBSan) ile Test
```bash
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build-asan
./build-asan/canvas_tests
```

### Windows (MSVC)
```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
.\build\Debug\ascii_tuval.exe
```

## Tamamlanan Özellikler
- **Z1–Z6:** `Point`, çerçeveli `Canvas`, çokbiçimli `Shape` hiyerarşisi (`Rectangle`, `Circle`, `Line`, `Text`), Rule of 5 derin kopyalı `Document`, `Stack<T>` + `const_iterator`, `geri`/`gecmis` ve komut dili.
- **E2:** `CommandError` istisna sınıfı (komut adı + hata nedeni).
- **E5:** Akış tabanlı `kaydet`, tek `geri` adımlı `yukle` ve `disa_aktar`.

## Komut Listesi

| Kategori | Komutlar |
| --- | --- |
| **Tuval ve Çizim** | `tuval <g> <y>`, `dikdortgen <x> <y> <g> <y> [f]`, `cerceve <x> <y> <g> <y> [f]`, `daire <cx> <cy> <r> [f]`, `cizgi <x1> <y1> <x2> <y2> [f]`, `metin <x> <y> <yazi>` |
| **Düzenleme** | `tasi <indis> <dx> <dy>`, `sil <indis>`, `one <indis>`, `arkaya <indis>`, `kopyala <indis>`, `temizle` |
| **Görünüm ve Geçmiş** | `liste`, `ciz`, `geri`, `gecmis`, `ornek` |
| **Dosya ve Sistem** | `kaydet <dosya>`, `yukle <dosya>`, `disa_aktar <dosya>`, `yardim` (`?`), `cikis` (`q`) |

## Örnek Kullanım

Program içinde `ornek`, `ciz` ve `liste` komutları çalıştırıldığında:

```text
+----------------------------------------+
|                                        |
|  ############         ooooooo          |
|  #          #       ooo     ooo        |
|  # MERHABA  #      oo         oo       |
|  #          #     ooo         ooo      |
|  ############      oo         oo       |
|                     ooo     ooo        |
|                       ooooooo          |
|  ====================================  |
|                                        |
+----------------------------------------+
> liste
0: cerceve 2 1 12 5 #
1: daire 26 4 3 o
2: metin 4 3 MERHABA
3: cizgi 2 8 37 8 =
```

## Dokümantasyon ve Demo Videosu
- **Sınıf Diyagramı:** `docs/class-diagram.png`
- **Teknik Rapor:** `docs/rapor.pdf` 
- **Demo Videosu:** 
