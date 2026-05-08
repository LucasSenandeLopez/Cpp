#include "constants.hpp"
#include "plotting_engine.hpp"
#include <array>
#include <vector>
#include <iostream>

//This is the function that will be plotted
inline double f(double const x){
    
    return x*x*x*x  -5*x*x  + 4.0;

}


int main(){

    std::array<double, G_IMAGE_WIDTH> F_of_x_in_grid; 
    

    evaluate_in_grid(F_of_x_in_grid, f);

    y_info_t y_info = get_y_info(F_of_x_in_grid);

    image_data img(y_info);

    fill_rendered_graph(img, F_of_x_in_grid, y_info, f);

    send_data_to_file(img, "/home/lucassenandelopez/Documents/Cpp/Plotting/res.ppm");


}