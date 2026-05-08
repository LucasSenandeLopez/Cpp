#include "constants.hpp"
#include <array>
#include <vector>
#include <cmath>
#include <cstdint>
#include <string>
#include <fstream>
#include <print>
#include <functional>


struct y_info_t {

    double y_lower_margin{};
    double y_begin{};
    double y_end{};
    double y_step{};
};

class image_data{
private:
    std::vector<std::uint8_t> M_red;
    std::vector<std::uint8_t> M_green;
    std::vector<std::uint8_t> M_blue;

    std::size_t M_lower_margin_row;

    std::size_t M_access(std::size_t const row, std::size_t const col) const;
    

public:

    image_data(y_info_t const & y_info);

    void fill_below(std::size_t const row, std::size_t const col);
    
    std::uint8_t get_red(std::size_t row, std::size_t col) const;
    std::uint8_t get_green(std::size_t row, std::size_t col) const;
    std::uint8_t get_blue(std::size_t row, std::size_t col) const;

};


y_info_t get_y_info(std::array<double, G_IMAGE_WIDTH> const & F_of_x_in_grid);

void evaluate_in_grid(std::array<double, G_IMAGE_WIDTH> & F_of_x_in_grid, 
                      std::function<double (double)> F);



double get_y_in_row(y_info_t const & y_info, std::size_t const row);

/*Performs binary search to obtain the row of the pixel in which y = F_X_val*/
std::size_t find_row_F(double const F_X_val, y_info_t const & y_info);



void fill_rendered_graph(image_data & img, 
                         std::array<double, G_IMAGE_WIDTH> const & F_of_x_in_grid,
                         y_info_t const & y_info,
                         std::function<double (double)> F);

//Prints the graph in a file in PPM3 format
void send_data_to_file(image_data const & img, std::string const & filepath);