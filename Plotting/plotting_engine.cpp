#include "constants.hpp"
#include "plotting_engine.hpp"
#include <array>
#include <vector>
#include <cmath>
#include <cstdint>
#include <string>
#include <fstream>
#include <print>
#include <functional>
#include <algorithm>


std::size_t image_data::M_access(std::size_t const row, std::size_t const col) const {
    return col*G_IMAGE_HEIGHT + row;
}


image_data::image_data(y_info_t const & y_info){

    M_lower_margin_row = find_row_F(y_info.y_lower_margin, y_info);

    M_red = std::vector<std::uint8_t>(G_IMAGE_SIZE, 255);
    M_green = std::vector<std::uint8_t>(G_IMAGE_SIZE, 255);
    M_blue = std::vector<std::uint8_t>(G_IMAGE_SIZE, 255);
}



//Fills the pixels below (col, row) in the color specified in constants.hpp
//and the pixel (col, row) in black 
void image_data::fill_below(std::size_t const row, std::size_t const col){
    
    for (std::size_t i = M_access(M_lower_margin_row, col); i < M_access(row, col); ++i){
        M_red[i] = G_RED_FILLING_VALUE;
        M_green[i] = G_GREEN_FILLING_VALUE;
        M_blue[i] = G_BLUE_FILLING_VALUE;
    }

    //(255,255,255) is RGB for black
    M_red[M_access(row, col)] = 0;
    M_green[M_access(row, col)] = 0;
    M_blue[M_access(row, col)] = 0;

}

std::uint8_t image_data::get_red(std::size_t row, std::size_t col) const {
    return M_red[M_access(row, col)];
}
std::uint8_t image_data::get_green(std::size_t row, std::size_t col) const {
    return M_green[M_access(row, col)];
}
std::uint8_t image_data::get_blue(std::size_t row, std::size_t col) const {
    return M_blue[M_access(row, col)];
}


/*Evaluates the function F at each point in the grid [G_X_BEGIN, G_X_END) with step
G_X_PIXEL_STEP and stores the result in F_of_x_in_grid*/
void evaluate_in_grid(std::array<double, G_IMAGE_WIDTH> & F_of_x_in_grid, 
                      std::function<double (double)> F)
{

    double x = G_X_BEGIN;

    for (std::size_t i = 0; i < G_IMAGE_WIDTH; ++i){
        F_of_x_in_grid[i] = F(x);

        x += G_X_PIXEL_STEP;
    }

}

//Gets the maximum and minimum value of y, as well as the step for the grid in each pixel
y_info_t get_y_info(std::array<double, G_IMAGE_WIDTH> const & F_of_x_in_grid){
    
    y_info_t y_info;


    
    double max_val = *std::max_element(F_of_x_in_grid.begin(), F_of_x_in_grid.end());
    double min_val = *std::min_element(F_of_x_in_grid.begin(), F_of_x_in_grid.end());

    //Because we need to add a margin, we need to make sure that whatever values 
    //we choose for the top (bottom) of the chart is higher (lower) than the
    // max (min) of the function in the interval. If the manual limits do not
    //fulfill this, they have to be overwritten
    if constexpr (G_SET_Y_LIMITS){


        max_val = (max_val > G_Y_END) ? max_val : G_Y_END;
        min_val = (min_val < G_Y_BEGIN) ? min_val : G_Y_BEGIN;
        
    }

    y_info.y_lower_margin = min_val;
    //We add a margin so a row is found for the maximum and minimum of the function
    double const margin =  0.025 * (max_val - min_val);

    y_info.y_end = max_val + margin;
    y_info.y_begin = min_val - margin;




    y_info.y_step = (y_info.y_end - y_info.y_begin)/G_IMAGE_HEIGHT; 

    return y_info;
}

//Gets the value of y corresponding to a given row in the image
double get_y_in_row(y_info_t const & y_info, std::size_t const row){
    return y_info.y_begin + y_info.y_step * static_cast<double>(row);
}

/*Performs binary search to obtain the row of the pixel in which y = F_X_val*/
std::size_t find_row_F(double const F_X_val, y_info_t const & y_info){

    const double tolerance = y_info.y_step;

    double test_y = (y_info.y_end + y_info.y_begin)/2.0;

    std::size_t row = G_IMAGE_HEIGHT/2;
    std::size_t row_ubound = G_IMAGE_HEIGHT;
    std::size_t row_lbound = 0;



    while (std::abs(test_y - F_X_val) > tolerance){

        //The correct row is above the current one
        if (test_y < F_X_val){
            row_lbound = row;
        } else {
            row_ubound = row;
        }

        row = (row_ubound + row_lbound)/2;

        test_y = get_y_in_row(y_info, row);

    }

    return row;

}



void fill_rendered_graph(image_data & img, 
                         std::array<double, G_IMAGE_WIDTH> const & F_of_x_in_grid,
                         y_info_t const & y_info,
                         std::function<double (double)> F){



    for (std::size_t column = 0; column < G_IMAGE_WIDTH; ++column){

        double x = G_X_BEGIN + column*G_X_PIXEL_STEP;

        std::size_t row_f = find_row_F(F(x), y_info);



        img.fill_below(row_f, column);

        
    }

}

//Prints the graph in a file in PPM3 format
void send_data_to_file(image_data const & img, std::string const & filepath){

    std::ofstream ppm_file(filepath);

    std::print(ppm_file, "P3\n{} {}\n255\n", G_IMAGE_WIDTH, G_IMAGE_HEIGHT);

    std::size_t row = G_IMAGE_HEIGHT - 1;

    do
    {
       for (std::size_t col = 0; col < G_IMAGE_WIDTH; ++col){
            std::print(ppm_file, "{} {} {}\n", 
                        img.get_red(row, col), 
                        img.get_green(row, col), 
                        img.get_blue(row, col));
        }
    } while (row-- != 0);


    

    ppm_file.close();

}
