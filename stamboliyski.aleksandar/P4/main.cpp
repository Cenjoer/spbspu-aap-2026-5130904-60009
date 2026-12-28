#include <iostream>
#include <stdexcept>
#include <cstdlib>

namespace stamboliyski
{
  bool inputStr(char *&arr, size_t &sizecount) noexcept
  {
    const size_t set_arr_size = 51;
    char temp_arr[set_arr_size];
    if (!(std::cin >> temp_arr))
    {
      return false;
    }
    sizecount = 0;
    size_t check = 0;
    for (size_t i = 0; i < set_arr_size; i++)
    {
      if (temp_arr[i] == '\0')
      {
        check = 1;
        i = set_arr_size;
      }
      if (check == 0)
      {
        sizecount++;
      }
    }
    arr = static_cast< char * >(malloc(sizecount + 1));
    if (arr == nullptr)
    {
      return false;
    }
    for (size_t i = 0; i < sizecount; i++)
    {
      arr[i] = temp_arr[i];
    }
    arr[sizecount] = '\0';
    return true;
  }

  void popin(char *&arr, size_t &index, char character)
  {
    arr[index] = character;
    index++;
  }

  void taskUniTwo(char *arr_one, const size_t size_one, char *arr_two, const size_t size_two, char *&bigar)
  {
    size_t higher = size_one;
    if (size_two > higher)
    {
      higher = size_two;
    }
    bigar = static_cast< char * >(malloc(size_one + size_two + 1));
    if (bigar == nullptr)
    {
      throw std::bad_alloc();
    }
    size_t index = 0;
    for (size_t i = 0; i < higher; i++)
    {
      if (size_one > i)
      {
        popin(bigar, index, arr_one[i]);
      }
      if (size_two > i)
      {
        popin(bigar, index, arr_two[i]);
      }
    }
    bigar[size_one + size_two] = '\0';
    std::cout << bigar << "\n";
  }

  void taskDgtSnd(char *arr_one, char *arr_two, const size_t size_two, char *&numarr)
  {
    const char const *const nums = {"0123456789"};
    const size_t size_nums_array = 10;
    size_t count = 0;
    for (size_t i = 0; i < size_two; i++)
    {
      for (size_t j = 0; j < size_nums_array; j++)
      {
        if (arr_two[i] == nums[j])
        {
          count++;
        }
      }
    }
    if (count > 0)
    {
      numarr = static_cast< char * >(malloc(count + 1));
      if (numarr == nullptr)
      {
        throw std::bad_alloc();
      }
      size_t index = 0;
      for (size_t i = 0; i < size_two; i++)
      {
        for (size_t j = 0; j < size_nums_array; j++)
        {
          if (arr_two[i] == nums[j])
          {
            popin(numarr, index, arr_two[i]);
          }
        }
      }
      numarr[count] = '\0';
      std::cout << arr_one << numarr << "\n";
    }
    else
    {
      std::cout << arr_one << "\n";
    }
  }
  void freeAll(char *str_one, char *str_two, char *bigarr, char *numarr)
  {
    free(str_one);
    free(str_two);
    free(bigarr);
    free(numarr);
  }
}

int main()
{
  const int bad_aloc_err = 1;
  char *str_one = nullptr;
  size_t size_one = 0;
  char *str_two = nullptr;
  size_t size_two = 0;
  char *bigarr = nullptr;
  char *numarr = nullptr;
  if ((!stamboliyski::inputn_str(str_one, size_one)) || (!stamboliyski::inputn_str(str_two, size_two)))
  {
    std::cerr << "Input error or bad alloc\n";
    stamboliyski::freeAll(str_one, str_two, bigarr, numarr);
    return bad_aloc_err;
  }
  std::cout << str_one << "\n"
            << str_two << "\n";
  bool bad_alloc_check = false;
  try
  {
    stamboliyski::task_uni_two(str_one, size_one, str_two, size_two, bigarr);
  }
  catch (const std::bad_alloc &e)
  {
    std::cerr << "Bad alloc at task uni two \n";
    bad_alloc_check = true;
  }
  try
  {
    stamboliyski::task_dgt_snd(str_one, str_two, size_two, numarr);
  }
  catch (const std::bad_alloc &e)
  {
    std::cerr << "Bad alloc at dgt snd \n";
    bad_alloc_check = true;
  }
  if (bad_alloc_check == true)
  {
    stamboliyski::freeAll(str_one, str_two, bigarr, numarr);
    return bad_aloc_err;
  }
  stamboliyski::freeAll(str_one, str_two, bigarr, numarr);
  return 0;
}
