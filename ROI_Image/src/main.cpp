 
#include <stdio.h>
#include <vector>
#include <opencv2/opencv.hpp>

// Добавить возможность выделять несколько прямоугольников
// Добавить возможность удалять лишние прямоугольники
// По выделенным прямоугольникам необходимо вырезать изображение.
// Окончание ввода прямоугольнков служит нажатие кнопки

using namespace cv;
using namespace std::literals;
 
int main(int argc, char** argv )
{
    if ( argc != 3 )
    {
      std::cout << "Необходмо передать два параметра, путь к исходному файлу и путь к папке сохранения выбранных фрагментов"s << std::endl;
        return -1;
    }
 
    Mat image;
    image = imread( argv[1], IMREAD_COLOR );
    namedWindow("ImageROI", cv::WINDOW_NORMAL);
    std::vector<Rect> roi_rect;
    selectROIs("ImageROI",image, roi_rect, true);
    for (size_t i = 0; i < roi_rect.size(); ++i){
      Mat roi_image = image(roi_rect[i]).clone();
      std::string filename = argv[2] + "/roi_"s + std::to_string(i) + 
	                 "_x"s + std::to_string(roi_rect[i].x) + 
	                 "_y"s + std::to_string(roi_rect[i].y) + 
	                 "_w"s + std::to_string(roi_rect[i].width) + 
 	                 "_h"s + std::to_string(roi_rect[i].height) + ".jpg"s;
        
        if (imwrite(filename, roi_image)) {
	  std::cout << "Сохранено: "s << filename << std::endl;
        } else {
	  std::cout << "Ошибка сохранения: "s << filename << std::endl;
        }
    }
    waitKey(0);
 
    return 0;
}
