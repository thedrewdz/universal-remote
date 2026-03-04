#include "ui_grid_layout.h"
#include "ui_setup.h"

UIGridLayout::UIGridLayout(uint8_t rows, uint8_t columns, uint8_t* rowSizes, uint8_t* columnSizes)
    : UILayout(WIDGET_TYPE_LAYOUT_GRID), rows(rows), columns(columns)
{
    if (rows > 8) rows = 8;
    if (columns > 8) columns = 8;
    memcpy(this->rowSizes, rowSizes, rows);
    memcpy(this->columnSizes, columnSizes, columns);
}

uint16_t UIGridLayout::getRowHeight(uint8_t row) const
{
    if (row >= rows) return 0;
    uint16_t rowHeight = rowSizes[row];
    if (rowHeight > 0) return rowHeight;
    //  since the height = 0, we need to calculate, but there may be other heights that are also flexible
    uint8_t factor = 1;
    uint16_t allocated = 0;
    for (uint8_t i = 0; i < rows; i++)
    {
        if (rowSizes[i] == 0)
        {
            factor += 1;
        }
        else
        {
            allocated += rowSizes[i];
        }
    }
    /// @todo this could result in a rounding error leaving a few pixels unallocated
    return (height - allocated) / factor;
}

uint16_t UIGridLayout::getColumnWidth(uint8_t column) const
{
    if (column >= columns) return 0;
    uint16_t columnWidth = columnSizes[column];
    if (columnWidth > 0) return columnWidth;
    //  since the width = 0, we need to calculate, but there may be other widths that are also flexible
    uint8_t factor = 1;
    uint16_t allocated = 0;
    for (uint8_t i = 0; i < columns; i++)
    {
        if (columnSizes[i] == 0)
        {
            factor += 1;
        }
        else
        {
            allocated += columnSizes[i];
        }
    }
    /// @todo this could result in a rounding error leaving a few pixels unallocated
    return (width - allocated) / factor;
}
