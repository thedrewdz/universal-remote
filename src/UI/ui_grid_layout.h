#pragma once

#include "ui_layout.h"

struct __attribute__((packed)) UIGridLayout : public UILayout
{
    /// @brief Number of rows in the grid
    uint8_t rows = 0;
    /// @brief Number of columns in the grid
    uint8_t columns = 0;
    /// @brief Size of each row in pixels. If a row size is 0, that row will expand to fill the available space.
    uint16_t rowSizes[8] = {0};
    /// @brief Size of each column in pixels. If a column size is 0, that column will expand to fill the available space.
    uint16_t columnSizes[8] = {0};

    /// @brief Total width of the grid in pixels.
    uint16_t width = 0;
    /// @brief Total height of the grid in pixels.
    uint16_t height = 0;

    UIGridLayout() = default;
    UIGridLayout(uint8_t rows, uint8_t columns, uint8_t* rowSizes, uint8_t* columnSizes);

    /// @brief Get the height of a specific row in pixels.
    /// @param row The row index
    /// @return Height of the row in pixels
    uint16_t getRowHeight(uint8_t row) const;
    /// @brief Get the width of a specific column in pixels.
    /// @param column The column index
    /// @return Width of the column in pixels
    uint16_t getColumnWidth(uint8_t column) const;
};