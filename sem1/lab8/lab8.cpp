#include <windows.h>

#include <cstdio>
#include <iostream>
#include <string>

using namespace std;

struct Team {
  char name[50];
  char city[50];
  int players;
  int points;
};

bool ReadTeam(Team* t) {
  string name, city;
  bool ok = true;

  cout << "Название команды: ";
  getline(cin >> ws, name);
  cout << "Город: ";
  getline(cin, city);

  if (name.empty() || city.empty() || name.size() >= 50 || city.size() >= 50) {
    cout << "Ошибка: некорректное имя или город\n";
    ok = false;
  }

  if (ok) {
    snprintf(t->name, sizeof(t->name), "%s", name.c_str());
    snprintf(t->city, sizeof(t->city), "%s", city.c_str());

    cout << "Количество игроков: ";
    if (!(cin >> t->players) || t->players < 1) {
      cout << "Ошибка: некорректное число игроков\n";
      ok = false;
    }
  }

  if (ok) {
    cout << "Очки: ";
    if (!(cin >> t->points) || t->points < 0) {
      cout << "Ошибка: некорректное число очков\n";
      ok = false;
    }
  }
  return ok;
}

// заменяет teams.dat содержимым temp.dat
bool ReplaceWithTemp() {
  bool ok = true;
  if (remove("teams.dat") != 0) {
    perror("Не удалось удалить teams.dat");
    ok = false;
  }
  if (ok && rename("temp.dat", "teams.dat") != 0) {
    perror("Не удалось переименовать temp.dat");
    ok = false;
  }
  return ok;
}

bool FormFile() {
  int n;
  bool ok = true;
  FILE* f = nullptr;

  cout << "Количество команд: ";
  if (!(cin >> n) || n < 1 || n > 100) {
    cout << "Ошибка: число команд от 1 до 100\n";
    ok = false;
  }

  if (ok) {
    f = fopen("teams.dat", "wb");
    if (!f) {
      perror("Не удалось открыть teams.dat");
      ok = false;
    }
  }

  for (int i = 0; ok && i < n; i++) {
    Team t;
    cout << "\nКоманда " << (i + 1) << ":\n";
    if (!ReadTeam(&t) || fwrite(&t, sizeof(Team), 1, f) != 1) {
      cout << "Ошибка записи\n";
      ok = false;
    }
  }

  if (f && fclose(f) != 0) ok = false;
  return ok;
}

void PrintFile() {
  FILE* f = fopen("teams.dat", "rb");
  if (!f) {
    perror("Не удалось открыть teams.dat");
  } else {
    cout << "\nСодержимое файла:\n";
    Team t;
    int count = 0;
    while (fread(&t, sizeof(Team), 1, f) == 1) {
      cout << t.name << " | " << t.city << " | игроков: " << t.players << " | очков: " << t.points
           << "\n";
      count++;
    }
    if (ferror(f)) cout << "Ошибка чтения\n";
    if (count == 0) cout << "(файл пуст)\n";
    fclose(f);
  }
}

bool DeleteTeams(int minPoints) {
  FILE* src = fopen("teams.dat", "rb");
  FILE* dst = fopen("temp.dat", "wb");
  bool ok = (src && dst);
  int removed = 0;
  Team t;

  if (!ok) perror("Ошибка открытия файлов");

  while (ok && fread(&t, sizeof(Team), 1, src) == 1) {
    if (t.points < minPoints) {
      removed++;
    } else if (fwrite(&t, sizeof(Team), 1, dst) != 1) {
      cout << "Ошибка записи\n";
      ok = false;
    }
  }
  if (ok && ferror(src)) {
    cout << "Ошибка чтения\n";
    ok = false;
  }

  if (src) fclose(src);
  if (dst && fclose(dst) != 0) ok = false;

  if (ok) ok = ReplaceWithTemp();
  if (ok) cout << "Удалено записей: " << removed << "\n";
  return ok;
}

bool AddTwoToBeginning() {
  Team new1, new2;
  bool ok = true;

  cout << "\nНовая команда 1:\n";
  if (!ReadTeam(&new1)) ok = false;

  if (ok) {
    cout << "\nНовая команда 2:\n";
    if (!ReadTeam(&new2)) ok = false;
  }

  FILE* src = nullptr;
  FILE* dst = nullptr;
  if (ok) {
    src = fopen("teams.dat", "rb");
    dst = fopen("temp.dat", "wb");
    if (!src || !dst) {
      perror("Ошибка открытия файлов");
      ok = false;
    }
  }

  if (ok) {
    if (fwrite(&new1, sizeof(Team), 1, dst) != 1 || fwrite(&new2, sizeof(Team), 1, dst) != 1) {
      cout << "Ошибка записи новых команд\n";
      ok = false;
    }
  }

  Team t;
  while (ok && fread(&t, sizeof(Team), 1, src) == 1) {
    if (fwrite(&t, sizeof(Team), 1, dst) != 1) {
      cout << "Ошибка копирования\n";
      ok = false;
    }
  }
  if (ok && ferror(src)) {
    cout << "Ошибка чтения\n";
    ok = false;
  }

  if (src) fclose(src);
  if (dst && fclose(dst) != 0) ok = false;
  if (ok) ok = ReplaceWithTemp();
  return ok;
}

int main() {
  SetConsoleOutputCP(CP_UTF8);
  bool ok = true;
  int minPoints;

  if (ok) ok = FormFile();
  if (ok) PrintFile();

  if (ok) {
    cout << "\nМинимальное число очков: ";
    if (!(cin >> minPoints) || minPoints < 0) {
      cout << "Ошибка: некорректное значение\n";
      ok = false;
    }
  }

  if (ok) ok = DeleteTeams(minPoints);
  if (ok) PrintFile();
  if (ok) ok = AddTwoToBeginning();
  if (ok) {
    cout << "\nИтоговый файл:\n";
    PrintFile();
  }
  if (!ok) cout << "Программа завершена с ошибкой\n";
  return 0;
}