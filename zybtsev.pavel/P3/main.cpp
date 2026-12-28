#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace zybtsev
{
  constexpr int exit_ok = 0;
  constexpr int exit_invalid_input = 1;
  constexpr int exit_overflow = 2;
  constexpr int exit_overexc = 3;

  const long long max_matrix_size = 10000000LL;
  const long long stack_size = 10000LL;

  long long min_anti_diagonal_sum(const long long* a, long long rows, long long cols)
  {
    if (rows == 0 || cols == 0)
    {
      return 0;
    }
    long long best = std::numeric_limits< long long >::max();
    for (long long s = 0; s <= rows + cols - 2; s++)
    {
      long long sum = 0;
      bool has = false;
      for (long long i = 0; i < rows; i++)
      {
        const long long j = s - i;
        if (j >= 0 && j < cols)
        {
          sum += a[i * cols + j];
          has = true;
        }
      }
      if (has && sum < best)
      {
        best = sum;
      }
    }
    return best == std::numeric_limits< long long >::max() ? 0 : best;
  }

  void spiral_process(long long* matrix, bool* visited, long long rows, long long cols, long long total)
  {
    if (total <= 0)
    {
      return;
    }
    for (long long i = 0; i < total; i++)
    {
      visited[i] = false;
    }
    const int dr[4] = {-1, 0, 1, 0};
    const int dc[4] = {0, 1, 0, -1};
    long long r = rows - 1, c = 0;
    int dir = 0;
    matrix[r * cols + c] -= 1;
    visited[r * cols + c] = true;
    long long count = 1, dec = 2;
    while (count < total)
    {
      long long nr = r + dr[dir];
      long long nc = c + dc[dir];
      bool moved = false;
      if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr * cols + nc])
      {
        r = nr;
        c = nc;
        moved = true;
      }
      else
      {
        dir = (dir + 1) % 4;
        nr = r + dr[dir];
        nc = c + dc[dir];
        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr * cols + nc])
        {
          r = nr;
          c = nc;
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

  bool read_matrix(std::ifstream& fin, long long* matrix, long long total)
  {
    if (total <= 0)
    {
      return true;
    }
    if (matrix == nullptr)
    {
      return false;
    }
    for (long long i = 0; i < total; i++)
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
    if (argc != 4)
    {
      return zybtsev::exit_invalid_input;
    }
    const char* num_str = argv[1];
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
    long long rows = 0, cols = 0;
    if (!(fin >> rows >> cols))
    {
      return zybtsev::exit_invalid_input;
    }
    if (rows < 0 || cols < 0)
    {
      return zybtsev::exit_invalid_input;
    }
    if (rows > 0 && cols > zybtsev::max_matrix_size / rows)
    {
      return zybtsev::exit_overflow;
    }
    const long long total = rows * cols;
    if (num == 1 && total > zybtsev::stack_size)
    {
      return zybtsev::exit_overflow;
    }
    long long stack_matrix[zybtsev::stack_size];
    bool stack_visited[zybtsev::stack_size];
    long long* matrix = nullptr;
    bool* visited = nullptr;
    if (num == 1)
    {
      matrix = stack_matrix;
      visited = stack_visited;
    }
    else
    {
      const long long n = (total > 0) ? total : 1;
      matrix = new long long[n];
      visited = new bool[n];
    }
    if (!zybtsev::read_matrix(fin, matrix, total))
    {
      if (num == 2)
      {
        delete[] matrix;
        delete[] visited;
      }
      return zybtsev::exit_invalid_input;
    }
    const long long min_sum = zybtsev::min_anti_diagonal_sum(matrix, rows, cols);
    zybtsev::spiral_process(matrix, visited, rows, cols, total);
    std::ofstream fout(argv[3]);
    if (!fout)
    {
      if (num == 2)
      {
        delete[] matrix;
        delete[] visited;
      }
      return zybtsev::exit_invalid_input;
    }
    fout << rows << " " << cols;
    for (long long i = 0; i < total; i++)
    {
      fout << " " << matrix[i];
    }
    fout << "\n";
    fout << min_sum << "\n";
    if (num == 2)
    {
      delete[] matrix;
      delete[] visited;
    }
    return zybtsev::exit_ok;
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
