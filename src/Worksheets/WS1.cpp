#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <iostream>
#include <string>

using namespace std;
using namespace cv;

// exercise 1
void showImage() {
    unsigned char img[704][576];
    
    for (int i = 0; i < 704; i++) {
        for (int j = 0; j < 576; j++) {
            img[i][j] = 127;
        }
    }

    Mat im(704, 576, CV_8UC1, img);
    
    imshow("Image", im);
    waitKey(0);
}

// exercise 2 and 3
void showImageOpenCV(const string& imageName) {
    Mat im = imread(imageName, IMREAD_UNCHANGED);

    if (im.empty()) {
        cout << "Could not open or find the image!" << endl;
        return;
    }

    cout << "channels: " << im.channels() << endl;
    cout << "cols: " << im.cols << endl;
    cout << "rows: " << im.rows << endl;

    //imshow("Image", im);
    //waitKey(0);

    for (int i = 0; i < im.rows; i++) {
        for (int j = 0; j < im.cols; j++) {
            if (i == 0 || i == im.rows - 1 || j == 0 || j == im.cols - 1) {
                if (im.channels() == 1) {
                    im.at<uchar>(i, j) = 255;
                }
                else if (im.channels() == 3) {
                    im.at<Vec3b>(i, j) = Vec3b(0, 0, 255);
                }
            }
        }
        cout << endl;
    }
    imshow("Image with border", im);
    waitKey(0);
}

// exercise 4
Mat extractGrayscaleChannel(const string& imageName, int channel) {
    Mat im = imread(imageName);

    //cvtColor(im, im, COLOR_BGR2RGB);

    if (im.empty()) {
        cout << "Could not open or find the image!" << endl;
        return im;
    }

    Mat channelImage(im.rows, im.cols, CV_8UC1, Scalar(0));

    for (int i = 0; i < im.rows; i++) {
        for (int j = 0; j < im.cols; j++) {
            if (im.channels() == 3) {
                Vec3b vecValue = im.at<Vec3b>(i, j);
                channelImage.at<uchar>(i, j) = vecValue[channel];
            }
        }
    }

    imshow(imageName, channelImage);
    waitKey(0);

    return channelImage;
}

// exercise 5
Mat convertToGrayscale(const string& imageName) {
    Mat im = imread(imageName);

    if (im.empty()) {
        cout << "Could not open or find the image!" << endl;
        return im;
    }

    Mat grayImage(im.rows, im.cols, CV_8UC1, Scalar(0));
    
    for (int i = 0; i < im.rows; i++) {
        for (int j = 0; j < im.cols; j++) {
            if (im.channels() == 3) {
                Vec3b vecValue = im.at<Vec3b>(i, j);
                grayImage.at<uchar>(i, j)  = vecValue[0] * 0.114 + vecValue[1] * 0.587 + vecValue[2] * 0.299;
            }
        }
    }

    imshow(imageName, grayImage);
    waitKey(0);

    return grayImage;
}

// exercise 6
Mat createNegative(const string& imageName) {
    Mat im = imread(imageName, IMREAD_UNCHANGED);

    if (im.empty()) {
        cout << "Could not open or find the image!" << endl;
        return im;
    }

    Mat invertedImage;

    if (im.channels() == 1) {
        invertedImage = Mat(im.rows, im.cols, CV_8UC1, Scalar(0));
    }
    else {
        invertedImage = Mat(im.rows, im.cols, CV_8UC3, Scalar(0));
    }

    for (int i = 0; i < im.rows; i++) {
        for (int j = 0; j < im.cols; j++) {
            if (im.channels() == 1) {
                invertedImage.at<uchar>(i, j) = 255 - im.at<uchar>(i, j);
            }
            else if (im.channels() == 3) {
                invertedImage.at<Vec3b>(i, j) = Vec3b(255, 255, 255) - im.at<Vec3b>(i, j);
            }
        }
    }
    imshow(imageName, invertedImage);
    waitKey(0);

    return invertedImage;
}

// exercise 7
Mat createNegativeMask(const string& imageName, const string& maskName = "") {
    Mat im = imread(imageName, IMREAD_UNCHANGED);

    if (im.empty()) {
        cout << "Could not open or find the image!" << endl;
        return im;
    }

    Mat invertedImage, mask;

    if (im.channels() == 1) {
        invertedImage = Mat(im.rows, im.cols, CV_8UC1, Scalar(0));
        mask = imread(maskName, IMREAD_GRAYSCALE);
    }
    else {
        invertedImage = Mat(im.rows, im.cols, CV_8UC3, Scalar(0));
    }

    for (int i = 0; i < im.rows; i++) {
        for (int j = 0; j < im.cols; j++) {
            if (im.channels() == 1) {
                if (mask.at<uchar>(i, j) != 0) {
                    invertedImage.at<uchar>(i, j) = 255 - im.at<uchar>(i, j);
                }
            }
            else if (im.channels() == 3) {
                Vec3b vecValue = im.at<Vec3b>(i, j);
                if ((vecValue[0] > 15) || (vecValue[1] > 15) || (vecValue[2] > 15)) {
                    invertedImage.at<Vec3b>(i, j) = Vec3b(255, 255, 255) - im.at<Vec3b>(i, j);
                }
            }
        }
    }
    imshow(imageName, invertedImage);
    waitKey(0);

    return invertedImage;
}

// exercise 8
Mat changeImageBrightness(const string& imageName, int brightness) {
    Mat im = imread(imageName, IMREAD_UNCHANGED);

    if (im.empty()) {
        cout << "Could not open or find the image!" << endl;
        return im;
    }

    Mat brightenedImage;
    im.convertTo(brightenedImage, im.type(), 1, brightness);

    //imshow(imageName, brightenedImage);
    //waitKey(0);

    return brightenedImage;
}

// exercise 9
Mat changeImageContrast(const string& imageName, double contrast) {
    Mat im = imread(imageName, IMREAD_UNCHANGED);

    if (im.empty()) {
        cout << "Could not open or find the image!" << endl;
        return im;
    }

    Mat contrastedImage;
    im.convertTo(contrastedImage, im.type(), contrast, 0);

    //imshow(imageName, contrastedImage);
    //waitKey(0);

    return contrastedImage;
}

// exercise 10
Mat calcHistogram(const Mat& imageName) {
    Mat im = imageName;

    if (im.empty()) {
        cout << "Could not open or find the image!" << endl;
        return im;
    }
    
    // Calculate the histogram
    Mat hist(256, 1, CV_32SC1, Scalar(0));
    
    for (int i = 0; i < im.rows; i++) {
        for (int j = 0; j < im.cols; j++) {
            uchar vecValue = im.at<uchar>(i, j);
            if (vecValue != 0) {
                int currentValue = hist.at<int>(vecValue, 0);
                hist.at<int>(vecValue, 0) = currentValue + 1;
            }
        }
    }

    // Create an image to display the histogram
	int histWidth = 800;
	int histHeight = 512;
	int binWidth = cvRound((double)histWidth / 256);
	Mat histImage(histHeight, histWidth, CV_8UC3, Scalar(0, 0, 0));
	//hist.at<int>(0, 0) = 0;
	Mat normalizedHist;
	normalize(hist, normalizedHist, 0, histHeight, cv::NORM_MINMAX);

	// Draw the histogram
	for (int i = 1; i < 256; ++i) {
		int vv = hist.at<int>(i, 0);
		line(histImage,
			Point(binWidth * (i - 1), histHeight - cvRound(normalizedHist.at<int>(i - 1, 0))),
			Point(binWidth * i, histHeight - cvRound(normalizedHist.at<int>(i, 0))),
			Scalar(255, 255, 255), // White color for the histogram
			2, 8, 0);
	}

	// Show the histogram
    imshow("Image", im);
	imshow("Histogram", histImage);
	waitKey(0); // Wait for a key press
	return hist;
}

int main () {
    int number;

    cout << "Exercise: ";
    cin >> number;

    switch (number) {
        case 1:
            showImage();
            break;
        case 2:
        case 3: 
            char imageType;

            cout << "Enter image (k/r): ";
            cin >> imageType;

            if (imageType == 'k') {
                showImageOpenCV("WS1/kidney.png");
            }
            else if (imageType == 'r') {
                showImageOpenCV("WS1/retina.tif");
            }
            else {
                cout << "Invalid image type!" << endl;
            }
            break;
        
        case 4: {
            int channel;
            cout << "Enter channel (0-2): ";
            cin >> channel;

            Mat channelImage = extractGrayscaleChannel("WS1/retina.tif", channel);
            break;
        }

        case 5: {
            Mat grayImage = convertToGrayscale("WS1/retina.tif");
            break;
        }

        case 6: {
            char imageType;

            cout << "Enter image (b/r): ";
            cin >> imageType;

            if (imageType == 'b') {
                Mat invertedImage = createNegative("WS1/breast_image.png");
            }
            else if (imageType == 'r') {
                Mat invertedImage = createNegative("WS1/retina.tif");
            }
            else {
                cout << "Invalid image type!" << endl;
            }
            break;
        }

        case 7: {
            char imageType;

            cout << "Enter image (b/r): ";
            cin >> imageType;

            if (imageType == 'b') {
                Mat invertedImage = createNegativeMask("WS1/breast_image.png", "WS1/breast_mask.png");
            }
            else if (imageType == 'r') {
                Mat invertedImage = createNegativeMask("WS1/retina.tif");
            }
            else {
                cout << "Invalid image type!" << endl;
            }
            break;
        }

        case 8: {
            int brightness;

            cout << "Enter brightness adjustment (-255 to 255): ";
            cin >> brightness;
            
            Mat brightnessImage = changeImageBrightness("WS1/breast_image.png", brightness);
            Mat hist = calcHistogram(brightnessImage);
            break;
        }

        case 9: {
            double contrast;

            cout << "Enter contrast adjustment (0.0 to 3.0): ";
            cin >> contrast;

            Mat contrastedImage = changeImageContrast("WS1/breast_image.png", contrast);
            Mat hist = calcHistogram(contrastedImage);
            break;
        }

        case 10: {
            Mat imageName = imread("WS1/breast_image.png", IMREAD_GRAYSCALE);
            Mat hist = calcHistogram(imageName);
            break;
        }
        default:
            cout << "Invalid exercise number!" << endl;
            break;
    }


    

    return 0; 
}
