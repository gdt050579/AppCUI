// Grid control: sorting keeps the cells of a row together. Runs on the in-memory test frontend (no terminal needed).
// Exit code 0 = all passed.

#include "AppCUI.hpp"

#include <array>
#include <cstdio>
#include <string>

using namespace AppCUI;
using namespace AppCUI::Application;
using namespace AppCUI::Controls;
using namespace AppCUI::Graphics;

static int failures = 0;
#define CHECK_TRUE(cond)                                                                                                \
    do                                                                                                                   \
    {                                                                                                                    \
        if (!(cond))                                                                                                     \
        {                                                                                                                \
            std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #cond);                                                \
            failures++;                                                                                                  \
        }                                                                                                                \
    } while (0)

class GridWindow : public Window
{
  public:
    GridWindow() : Window("Grid", "d:c,w:100%,h:100%", WindowFlags::None)
    {
    }
};

using Row = std::array<const char*, 3>;

// the row `y` holds exactly these cells, in this order
static bool RowIs(Reference<Grid> grid, uint32 y, const Row& expected)
{
    for (uint32 x = 0; x < expected.size(); x++)
    {
        const auto value = grid->GetCellContent(x, y);
        if (!value.has_value() || (value.value() != expected[x]))
        {
            std::printf(
                  "  row %u, column %u: '%s' instead of '%s'\n",
                  y,
                  x,
                  value.has_value() ? value->c_str() : "<none>",
                  expected[x]);
            return false;
        }
    }
    return true;
}

static void SortingKeepsRowsTogether()
{
    CHECK_TRUE(InitForTests(100, 30, InitializationFlags::None, true));
    auto window = std::make_unique<GridWindow>();
    auto grid   = Factory::Grid::Create(window.get(), "d:c,w:100%,h:100%", 3, 4, GridFlags::Sort | GridFlags::DisableDuplicates);
    const Row rows[] = {
        { "where.exe", "45056", "PE" },
        { "notes.txt", "52", "text" },
        { "sample.js", "26622", "script" },
        { "a.bin", "7", "data" },
    };
    for (uint32 y = 0; y < 4; y++)
        for (uint32 x = 0; x < 3; x++)
            CHECK_TRUE(grid->UpdateCell(x, y, rows[y][x]));
    CHECK_TRUE(grid->UpdateHeaderValues({ "name", "size", "type" }));

    // nothing sorts the rows until asked: they keep the order they were given in (the order of a CSV file)
    for (uint32 y = 0; y < 4; y++)
        CHECK_TRUE(RowIs(grid, y, rows[y]));

    // Sort(): the rows by the first column (no column was chosen yet), every cell of a row moves with it
    grid->Sort();
    CHECK_TRUE(RowIs(grid, 0, rows[3]));
    CHECK_TRUE(RowIs(grid, 1, rows[1]));
    CHECK_TRUE(RowIs(grid, 2, rows[2]));
    CHECK_TRUE(RowIs(grid, 3, rows[0]));

    // a changed cell with sort = true: the rows, by the column of that cell (here "type")
    CHECK_TRUE(grid->UpdateCell(2, 0, "zzz", TextAlignament::Left, true)); // row 0 is a.bin
    CHECK_TRUE(RowIs(grid, 0, { "where.exe", "45056", "PE" }));
    CHECK_TRUE(RowIs(grid, 1, { "sample.js", "26622", "script" }));
    CHECK_TRUE(RowIs(grid, 2, { "notes.txt", "52", "text" }));
    CHECK_TRUE(RowIs(grid, 3, { "a.bin", "7", "zzz" }));

    // the same through the cell index (column = index % columns: 4 -> column 1, row 1 = sample.js); the values are
    // text, so "1" < "45056" < "52" < "7"
    CHECK_TRUE(grid->UpdateCell(4U, "1", TextAlignament::Left, true));
    CHECK_TRUE(RowIs(grid, 0, { "sample.js", "1", "script" }));
    CHECK_TRUE(RowIs(grid, 1, { "where.exe", "45056", "PE" }));
    CHECK_TRUE(RowIs(grid, 2, { "notes.txt", "52", "text" }));
    CHECK_TRUE(RowIs(grid, 3, { "a.bin", "7", "zzz" }));

    // Sort() again: by the column sorted last (column 1), the order stays
    grid->Sort();
    CHECK_TRUE(RowIs(grid, 0, { "sample.js", "1", "script" }));
    CHECK_TRUE(RowIs(grid, 3, { "a.bin", "7", "zzz" }));

    // out of range
    CHECK_TRUE(!grid->GetCellContent(3, 0).has_value());
    CHECK_TRUE(!grid->GetCellContent(0, 4).has_value());
    // a cell past the last column (a CSV row with more fields) is refused: it must not land in the next row
    CHECK_TRUE(!grid->UpdateCell(3, 0, "extra"));
    CHECK_TRUE(!grid->UpdateCell(0, 4, "extra"));
    CHECK_TRUE(RowIs(grid, 1, { "where.exe", "45056", "PE" }));

    Application::AddWindow(std::move(window));
    Application::RunTestScript(""); // shuts the application down
}

int main()
{
    SortingKeepsRowsTogether();
    if (failures == 0)
        std::printf("All grid tests passed\n");
    return failures == 0 ? 0 : 1;
}
