#include <fstream>
#include <iostream>
#include <string>

// var 1

template <typename T>
void descendingSort(T *arr, unsigned int size,
                    unsigned int *to_compare = nullptr) {
  if (to_compare) {
    for (unsigned int i = 1; i < size; ++i) {
      for (unsigned int j = i; j > 0; --j) {
        if (to_compare[j - 1] > to_compare[j])
          break;
        std::swap(to_compare[j - 1], to_compare[j]);
        std::swap(arr[j - 1], arr[j]);
      }
    }
  } else {
    for (unsigned int i = 1; i < size; ++i) {
      for (unsigned int j = i; j > 0; --j) {
        if (arr[j - 1] > arr[j])
          break;
        std::swap(arr[j - 1], arr[j]);
      }
    }
  }
}

void firstClause() {
  wchar_t str[101];
  wchar_t vowel_letters[] = {L'а', L'е', L'ё', L'и', L'о', L'у',
                             L'ъ', L'ы', L'ь', L'э', L'ю', L'я'};
  std::wcin >> str;

  int i = 0;
  do {
    for (wchar_t e : vowel_letters) {
      if (str[i] == L'ё') {
        str[i] = L'Ё';
        break;
      }
      if (str[i] == e) {
        str[i] = e + (L'Я' - L'я');
        break;
      }
    }
  } while (str[++i] != '\0');

  std::wcout << str;
}

unsigned int transformString(std::wstring &str, wchar_t letter) {
  unsigned int i = str.length();
  while (i - 1 >= 0 && !iswalpha(str[i - 1])) {
    str.pop_back();
    --i;
  }
  if (i == 0 || towlower(str[i - 1]) != letter)
    return 0;

  i = 0;
  while (!iswalpha(str[0]) && !iswdigit(str[0])) {
    str.erase(str.begin(), str.begin() + 1);
  }

  unsigned int length = 0;
  for (auto &e : str)
    if (iswalpha(e)) {
      e = towlower(e);
      ++length;
    }
  return length;
}

void secondClause() {
  std::wifstream input_f("input.txt");
  unsigned int n;
  wchar_t letter;
  input_f >> n;
  input_f >> letter;
  input_f.close();
  letter = towlower(letter);

  std::wifstream f("text.txt");
  std::wstring *strings = new std::wstring[n];
  unsigned int *lengths = new unsigned int[n]{}; // SWAG
  for (unsigned int i = 0; i < n; ++i)
    lengths[i] = (unsigned int)-1;

  std::wstring str;
  unsigned int length;
  while (!f.eof()) {
    f >> str;
    std::wcout << str << "  /  ";

    length = transformString(str, letter);
    if (length) {
      std::wcout << str << " " << length;
      unsigned int max_length = 1, index = 0;

      bool repeated = false;
      for (unsigned int i = 0; i < n; ++i) {
        if (lengths[i] == length && str == strings[i]) {
          repeated = true;
          break;
        }
        if (lengths[i] > max_length) {
          max_length = lengths[i];
          index = i;
        }
      }
      if (!repeated && max_length > length) {
        strings[index] = str;
        lengths[index] = length;
      }
    }
    std::wcout << std::endl;
  }
  f.close();

  descendingSort(strings, n, lengths);
  for (unsigned int i = 0; i < n; ++i)
    std::wcout << lengths[i] << std::endl;
  std::wofstream output("result.txt");
  for (unsigned int i = 0; i < n; ++i) {
    if (!strings[i].empty())
      output << strings[i] << std::endl;
  }

  delete[] strings;
  delete[] lengths;
}

int main() {
  std::setlocale(LC_ALL, "ru_RU.utf8");
  std::locale::global(std::locale("ru_RU.utf8"));

  for (wchar_t e = L'a'; e <= L'z'; ++e) {
    std::wcout << e << " / " << (int)e << "  |  " << (wchar_t)towupper(e)
               << " / " << towupper(e) << std::endl;
  }
  for (wchar_t e = L'а'; e <= L'е'; ++e) {
    std::wcout << e << " / " << (int)e << "  |  " << (wchar_t)towupper(e)
               << " / " << towupper(e) << std::endl;
  }
  std::wcout << L'ё' << " / " << (int)L'ё' << "  |  " << L'Ё'
             << " / " << (int)L'Ё' << std::endl;
  for (wchar_t e = L'ж'; e <= L'я'; ++e) {
    std::wcout << e << " / " << (int)e << "  |  " << (wchar_t)towupper(e)
               << " / " << towupper(e) << std::endl;
  }
  for (char e = '0'; e <= '9'; ++e) {
    std::wcout << e << " / " << (int)e << std::endl;
  }
  char puncts[] = {'.', ',', ';', ':', '!', '?', '-', '"'};
  for (char e : puncts) {
    std::wcout << e << " / " << (int)e << std::endl;
  }

  short flag;
  std::wcout << "choose (1/2): ";
  std::wcin >> flag;

  switch (flag) {
  case 1:
    firstClause();
    break;
  case 2:
    secondClause();
    break;
  }

  return 0;
}