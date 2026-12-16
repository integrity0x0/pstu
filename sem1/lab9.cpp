#include <cstddef>
#include <cstdio>
#include <utility>

constexpr std::size_t kMaxLine = 256;
constexpr const char* kFileF1 = "f1.txt";
constexpr const char* kFileF2 = "f2.txt";

constexpr char32_t kLetterA = U'а';
constexpr char32_t kVowels[] = U"аеёиоуыэюя";
constexpr char32_t kConsonants[] = U"бвгджзйклмнпрстфхцчшщ";

// рандом текст
constexpr const char* kF1Lines[] = {
    "Арбуз спелый и сладкий",        "Берег моря был пустым",    "Автобус пришёл вовремя",
    "Солнце садилось за горы",       "Алгоритм работает быстро", "Ночью выпал первый снег",
    "Астрономия изучает звёзды",     "Аня читает толстую книгу", "Дорога вела через лес",
    "Август в этом году был жарким", "Мост строили почти год",   "Апельсин лежал на столе",
};
constexpr std::size_t kF1LinesCount = sizeof(kF1Lines) / sizeof(kF1Lines[0]);

// ---------- работа с UTF-8 ----------

// Читает один символ UTF-8 из строки s, начиная с pos, и сдвигает pos.
char32_t NextCodePoint(const char* s, std::size_t& pos) {
  unsigned char c = static_cast<unsigned char>(s[pos]);
  char32_t cp = c;
  std::size_t extra = 0;
  if (c >= 0xF0) {
    cp = c & 0x07;
    extra = 3;
  } else if (c >= 0xE0) {
    cp = c & 0x0F;
    extra = 2;
  } else if (c >= 0xC0) {
    cp = c & 0x1F;
    extra = 1;
  }
  ++pos;
  for (std::size_t k = 0; k < extra && s[pos] != '\0'; ++k) {
    cp = (cp << 6) | (static_cast<unsigned char>(s[pos]) & 0x3F);
    ++pos;
  }
  return cp;
}

char32_t ToLowerRu(char32_t c) {
  char32_t res = c;
  if (c >= U'А' && c <= U'Я') {
    res = c + (U'а' - U'А');
  } else if (c == U'Ё') {
    res = U'ё';
  }
  return res;
}

bool IsInSet(const char32_t* set, char32_t c) {
  bool found = false;
  for (std::size_t i = 0; set[i] != 0; ++i) {
    if (set[i] == c) {
      found = true;
    }
  }
  return found;
}

bool IsConsonant(char32_t c) { return IsInSet(kConsonants, ToLowerRu(c)); }

// ---------- проверки строки ----------

bool StartsWithA(const char* s) {
  std::size_t pos = 0;
  char32_t first = NextCodePoint(s, pos);
  return ToLowerRu(first) == kLetterA;
}

std::size_t CountConsonants(const char* s) {
  std::size_t pos = 0;
  std::size_t count = 0;
  while (s[pos] != '\0') {
    if (IsConsonant(NextCodePoint(s, pos))) {
      ++count;
    }
  }
  return count;
}

// ---------- работа с файлами ----------

// Формирование файла F1.
void CreateFile(const char* path) {
  std::FILE* f = std::fopen(path, "w");
  if (f != nullptr) {
    for (std::size_t i = 0; i < kF1LinesCount; ++i) {
      std::fputs(kF1Lines[i], f);
      std::fputs("\n", f);
    }
    std::fclose(f);
  } else {
    std::printf("Не удалось создать файл %s\n", path);
  }
}

// Печать файла с номерами строк.
void PrintFile(const char* path) {
  std::FILE* f = std::fopen(path, "r");
  if (f != nullptr) {
    char buf[kMaxLine];
    std::size_t lineNo = 0;
    while (std::fgets(buf, kMaxLine, f) != nullptr) {
      ++lineNo;
      std::printf("%2zu: %s", lineNo, buf);
    }
    std::fclose(f);
  } else {
    std::printf("Не удалось открыть файл %s\n", path);
  }
}

// Пункт 1: копирует из F1 в F2 строки, начинающиеся на «А» и лежащие
// между строками n1 и n2 (границы включены). Возвращает число скопированных.
std::size_t CopyLines(const char* pathIn, const char* pathOut, std::size_t n1, std::size_t n2) {
  std::FILE* in = std::fopen(pathIn, "r");
  std::FILE* out = std::fopen(pathOut, "w");
  std::size_t copied = 0;
  if (in != nullptr && out != nullptr) {
    char buf[kMaxLine];
    std::size_t lineNo = 0;
    while (std::fgets(buf, kMaxLine, in) != nullptr) {
      ++lineNo;
      if (lineNo >= n1 && lineNo <= n2 && StartsWithA(buf)) {
        std::fputs(buf, out);
        ++copied;
      }
    }
  } else {
    std::printf("Ошибка открытия файлов\n");
  }
  if (in != nullptr) {
    std::fclose(in);
  }
  if (out != nullptr) {
    std::fclose(out);
  }
  return copied;
}

// Пункт 2: номер строки (с 1) с наибольшим числом согласных. 0, если файл пуст.
// При равенстве выбирается первая такая строка.
std::size_t FindMaxConsonantsLine(const char* path, std::size_t& maxCount) {
  std::FILE* f = std::fopen(path, "r");
  std::size_t maxLine = 0;
  maxCount = 0;
  if (f != nullptr) {
    char buf[kMaxLine];
    std::size_t lineNo = 0;
    while (std::fgets(buf, kMaxLine, f) != nullptr) {
      ++lineNo;
      std::size_t cnt = CountConsonants(buf);
      if (maxLine == 0 || cnt > maxCount) {
        maxLine = lineNo;
        maxCount = cnt;
      }
    }
    std::fclose(f);
  }
  return maxLine;
}

int main() {
  CreateFile(kFileF1);
  std::printf("Файл F1:\n");
  PrintFile(kFileF1);

  std::size_t n1 = 0;
  std::size_t n2 = 0;
  std::printf("\nВведите N1 и N2: ");
  if (std::scanf("%zu %zu", &n1, &n2) == 2) {
    if (n1 > n2) {
      std::swap(n1, n2);
    }
    std::size_t copied = CopyLines(kFileF1, kFileF2, n1, n2);
    std::printf("\nФайл F2 (скопировано строк: %zu):\n", copied);
    PrintFile(kFileF2);

    std::size_t maxCount = 0;
    std::size_t line = FindMaxConsonantsLine(kFileF2, maxCount);
    if (line != 0) {
      std::printf("\nБольше всего согласных (%zu) в строке %zu файла F2\n", maxCount, line);
    } else {
      std::printf("\nF2 пуст, искать нечего\n");
    }
  } else {
    std::printf("Неверный ввод\n");
  }
  return 0;
}