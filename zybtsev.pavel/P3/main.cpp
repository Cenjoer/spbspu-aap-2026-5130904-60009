#include <iostream>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <cstddef>
#include <memory>

namespace zybtsev
{
  constexpr int exit_ok = 0;
  constexpr int exit_invalid_input = 1;
  constexpr int exit_overflow = 2;
  constexpr int exit_overexc = 3;

  constexpr int expected_argc = 4;
  constexpr int stack_mode = 1;
  constexpr int heap_mode = 2;

  constexpr size_t max_matrix_size = 10000000;
  constexpr size_t stack_size = 10000;

  long long min_anti_diagonal_sum(const long long* a, size_t rows, size_t cols)
  {
    if (rows == 0 || cols == 0)
    {
      return 0;
    }
    long long best = std::numeric_limits< long long >::max();
    for (size_t s = 0; s <= rows + cols - 2; s++)
    {
      long long sum = 0;
      bool has = false;
      for (size_t i = 0; i < rows; i++)
      {
        if (s >= i)
        {
          const size_t j = s - i;
          if (j < cols)
          {
            sum += a[i * cols + j];
            has = true;
          }
        }
      }
      if (has && sum < best)
      {
        best = sum;
      }
    }
    return best == std::numeric_limits< long long >::max() ? 0 : best;
  }

  void spiral_process(long long* matrix, bool* visited, size_t rows, size_t cols, size_t total)
  {
    if (total <= 0)
    {
      return;
    }
    for (size_t i = 0; i < total; i++)
    {
      visited[i] = false;
    }
    const int dr[4] = {-1, 0, 1, 0};
    const int dc[4] = {0, 1, 0, -1};
    size_t r = rows - 1, c = 0;
    int dir = 0;
    matrix[r * cols + c] -= 1;
    visited[r * cols + c] = true;
    size_t count = 1;
    long long dec = 2;
    while (count < total)
    {
      const long long nr = static_cast< long long >(r) + dr[dir];
      const long long nc = static_cast< long long >(c) + dc[dir];
      bool moved = false;
      if (nr >= 0 && static_cast< size_t >(nr) < rows &&
          nc >= 0 && static_cast< size_t >(nc) < cols &&
          !visited[static_cast< size_t >(nr) * cols + static_cast< size_t >(nc)])
      {
        r = static_cast< size_t >(nr);
        c = static_cast< size_t >(nc);
        moved = true;
      }
      else
      {
        dir = (dir + 1) % 4;
        const long long next_r = static_cast< long long >(r) + dr[dir];
        const long long next_c = static_cast< long long >(c) + dc[dir];
        if (next_r >= 0 && static_cast< size_t >(next_r) < rows &&
            next_c >= 0 && static_cast< size_t >(next_c) < cols &&
            !visited[static_cast< size_t >(next_r) * cols + static_cast< size_t >(next_c)])
        {
          r = static_cast< size_t >(next_r);
          c = static_cast< size_t >(next_c);
          moved = true;
        }
      }
      if (!moved)
      {
        break;
      }
      matrix[r * cols + c] -= dec;
      visited[r * cols + c] = true;
      count++;
      dec++;
    }
  }

  bool read_matrix(std::ifstream& fin, long long* matrix, size_t total)
  {
    if (total <= 0)
    {
      return true;
    }
    if (matrix == nullptr)
    {
      return false;
    }
    for (size_t i = 0; i < total; i++)
    {
      if (!(fin >> matrix[i]))
      {
        return false;
      }
    }
    return true;
  }
}

int main(int argc, char* argv[])
{
  try
  {
    if (argc != zybtsev::expected_argc)
    {
      return zybtsev::exit_invalid_input;
    }
    const char* const num_str = argv[1];
    if (std::strcmp(num_str, "1") != 0 && std::strcmp(num_str, "2") != 0)
    {
      return zybtsev::exit_invalid_input;
    }
    const int num = num_str[0] - '0';
    std::ifstream fin(argv[2]);
    if (!fin)
    {
      return zybtsev::exit_invalid_input;
    }
    long long input_rows = 0, input_cols = 0;
    if (!(fin >> input_rows >> input_cols))
    {
      return zybtsev::exit_invalid_input;
    }
    if (input_rows < 0 || input_cols < 0)
    {
      return zybtsev::exit_invalid_input;
    }
    if (static_cast< size_t >(input_rows) > 0 &&
        static_cast< size_t >(input_cols) >
        zybtsev::max_matrix_size / static_cast< size_t >(input_rows))
    {
      return zybtsev::exit_overflow;
    }
    const size_t rows = static_cast< size_t >(input_rows);
    const size_t cols = static_cast< size_t >(input_cols);
    const size_t total = rows * cols;
    if (num == zybtsev::stack_mode && total > zybtsev::stack_size)
    {
      return zybtsev::exit_overflow;
    }

    auto process = [&](long long* matrix, bool* visited)
    {
      if (!zybtsev::read_matrix(fin, matrix, total))
      {
        return zybtsev::exit_invalid_input;
      }
      const long long min_sum = zybtsev::min_anti_diagonal_sum(matrix, rows, cols);
      zybtsev::spiral_process(matrix, visited, rows, cols, total);
      std::ofstream fout(argv[3]);
      if (!fout)
      {
        return zybtsev::exit_invalid_input;
      }
      fout << rows << " " << cols;
      for (size_t i = 0; i < total; i++)
      {
        fout << " " << matrix[i];
      }
      fout << "\n";
      fout << min_sum << "\n";
      if (!fout)
      {
        return zybtsev::exit_invalid_input;
      }
      return zybtsev::exit_ok;
    };

    if (num == zybtsev::stack_mode)
    {
      long long stack_matrix[zybtsev::stack_size];
      bool stack_visited[zybtsev::stack_size];
      return process(stack_matrix, stack_visited);
    }
    else if (num == zybtsev::heap_mode)
    {
      const size_t n = (total > 0) ? total : 1;
      std::unique_ptr< long long[] > matrix(new long long[n]);
      std::unique_ptr< bool[] > visited(new bool[n]);
      return process(matrix.get(), visited.get());
    }
    return zybtsev::exit_invalid_input;
  }
  catch (const std::bad_alloc &)
  {
    return zybtsev::exit_overflow;
  }
  catch (...)
  {
    return zybtsev::exit_overexc;
  }
}
