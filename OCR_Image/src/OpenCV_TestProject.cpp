//============================================================================
// Name        : OpenCV_TestProject.cpp
// Author      : VitaSan
// Version     :
// Copyright   : -
// Description : Hello World in C++, Ansi-style
//============================================================================

#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/imgcodecs.hpp>
#include <tesseract/baseapi.h>
#include <hunspell/hunspell.hxx>

using namespace cv;

void PreprocessImage(cv::Mat &in_img, int ksize)
{
    // Grayscale
    cv::Mat result_image;

    cv::cvtColor(in_img, in_img,  cv::COLOR_BGR2GRAY);

    // Denoising
    cv::medianBlur(in_img, in_img, ksize);
//
//   // Binaryization
    cv::threshold(in_img, in_img, 0, 255, cv::THRESH_BINARY + cv::THRESH_OTSU);
//
//   // Inverse the binary image
    in_img = 255 - in_img;
}

char* RemoveLastChar(const char* str) {

    size_t len = strlen(str);

    if (len == 0) {
        return NULL; // Или можно вернуть пустую строку
    }

    char* new_str = (char*)malloc(len); // len - 1 + 1 для завершающего нуля
    if (new_str == NULL) {
        return NULL; // Проверка на успешное выделение памяти
    }

    strncpy(new_str, str, len - 1);

    new_str[len - 1] = '\0';

    return new_str;
}

int main(int argc, char **argv)
{

    if (argc != 2)
    {
        printf("Картинка не выбрана \n");
        return -1;
    }
    cv::Mat image;
    image = cv::imread(argv[1], cv::IMREAD_COLOR);

    if (!image.data)
    {
        printf("Картинка не загружена \n");
        return -1;
    }

    tesseract::TessBaseAPI *ocr = new tesseract::TessBaseAPI();
    if (ocr->Init(NULL, "eng+rus"))
    {
        std::cerr << "Не удалось инициализировать Tesseract." << std::endl;
        return -1;
    }
    // Выбор ROI с помощью мыши
    cv::Rect roi = cv::selectROI("Select ROI", image);

    // Выделение выбранной области
    cv::Mat roiImage = image(roi);

    // Отображение изображений
    //cv::imshow("Original Image", image);

    int ksize = 3;
    PreprocessImage(roiImage, ksize);

    ocr->SetImage(roiImage.data, roiImage.cols, roiImage.rows, 1,
            roiImage.step[0]);
    ocr->Recognize(0);
    tesseract::ResultIterator *ri = ocr->GetIterator();
    tesseract::PageIteratorLevel level = tesseract::RIL_WORD;

    Hunspell *hunspell = new Hunspell("ru_RU.aff", "ru_RU.dic");
    size_t word_size;

    if (ri != 0)
    {
        do
        {
            const char *word = ri->GetUTF8Text(level);
            int conf = ri->Confidence(level);
            if (conf > 60)
            { // Фильтрация по уверенности
                word_size = strlen(word);
             if(word_size > 1){
                 for (int i = 0; word[i] != '\0'; i++) {
                     if(word[i] == ',') word = RemoveLastChar(word);
                     if(word[i] == '.') word = RemoveLastChar(word);
                     if(word[i] == ':') word = RemoveLastChar(word);
                }

                if (!hunspell->spell(word)) {

                        std::cout << "Неправильное слово: " << word << std::endl;
                        int x1, y1, x2, y2;
                        ri->BoundingBox(level, &x1, &y1, &x2, &y2);
                        cv::rectangle(roiImage, cv::Point(x1, y1), cv::Point(x2, y2),
                           cv::Scalar(255, 255, 0), 2);
                    }
                }
            }
            delete[] word; // Освобождение памяти
        }
        while (ri->Next(level));
    }

//  cv::namedWindow( "Display Image", cv::WINDOW_AUTOSIZE );
//  cv::imshow( "Display Image", image );

    imwrite("roi.jpg", roiImage);

    cv::waitKey(0);

    return 0;
}
