#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <iostream>
#include <string>

using namespace std;
using namespace cv;

// exercise 1
Mat meanFilter(const string& imageName, int kernelSize = 3) {
    Mat im = imread(imageName, IMREAD_GRAYSCALE);

    if (im.empty()) {
        cout << "Could not open or find the image!" << endl;
        return im;
    }
    int pad = kernelSize / 2;
    Mat paddedImage;
    
    copyMakeBorder(im, paddedImage, pad, pad, pad, pad, BORDER_CONSTANT);
    Mat filterImage(im.rows, im.cols, CV_8UC1, Scalar(0));
    
    for (int i= pad; i < paddedImage.rows - pad; i++) {
        for (int j = pad; j < paddedImage.cols - pad; j++) {
            int sum = 0;
            for (int k = -pad; k <= pad; k++) {
                for (int l = -pad; l <= pad; l++) {
                    sum += paddedImage.at<uchar>(i + k, j + l);
                }
            }
            filterImage.at<uchar>(i - pad, j - pad) = static_cast<int>(round(float(sum) / (kernelSize * kernelSize)));
        }
    }

    Mat combinedImage;
    hconcat(im, filterImage, combinedImage);

    imshow("Mean Filter", combinedImage);
    waitKey(0);

    return filterImage;
}

// exercise 2
Mat medianFilter(const string& imageName, int kernelSize = 3) {
    Mat im = imread(imageName, IMREAD_GRAYSCALE);

    if (im.empty()) {
        cout << "Could not open or find the image!" << endl;
        return im;
    }

    int pad = kernelSize / 2;
    Mat paddedImage;

    copyMakeBorder(im, paddedImage, pad, pad, pad, pad, BORDER_CONSTANT);
    Mat filterImage(im.rows, im.cols, CV_8UC1, Scalar(0));

    for (int i = pad; i < paddedImage.rows - pad; i++) {
        for (int j = pad; j < paddedImage.cols - pad; j++) {
            vector<uchar> neighborhood;
            for (int k = -pad; k <= pad; k++) {
                for (int l = -pad; l <= pad; l++) {
                    neighborhood.push_back(paddedImage.at<uchar>(i + k, j + l));
                }
            }
            sort(neighborhood.begin(), neighborhood.end());
            filterImage.at<uchar>(i - pad, j - pad) = static_cast<int>(neighborhood[neighborhood.size() / 2]);
        }
    }

    Mat combinedImage;
    hconcat(im, filterImage, combinedImage);

    imshow("Median Filter", combinedImage);
    waitKey(0);

    return filterImage;
}

// exercise 3
Mat GaussianKernel(int kernelsize, int sigma) {

	int w = kernelsize / 2;

	Mat Gauss(kernelsize, kernelsize, CV_64F, Scalar(0));

	// Fill the kernel using the Gaussian formula
	for (int i = -w; i <= w; i++) {
		for (int j = -w; j <= w; j++) {
			double value = (1 / (2 * 3.14 * sigma * sigma)) *
				exp(-((i * i + j * j) / (2 * sigma * sigma)));
			Gauss.at<double>(i + w, j + w) = value;
		}
	}

	// Normalize the kernel
	Gauss /= sum(Gauss)[0]; // Normalize so the sum of all elements equals 1

	return Gauss;
}

// exercise 4
Mat ConvFilter(const string& imageName, Mat kernel, const string& namewindow = "Image") {

	Mat im = imread(imageName, IMREAD_GRAYSCALE);

	if (im.empty()) {
		cout << "Could not open or find the image";
		return im;
	}

	int pad = kernel.cols / 2;
	cout << kernel << endl;
	Mat paddedImage;
	// Add padding to the input image
	copyMakeBorder(im, paddedImage, pad, pad, pad, pad, BORDER_CONSTANT);

	Mat filter_img(im.rows, im.cols, CV_64F, Scalar(0));

	for (int i = pad; i < paddedImage.rows - pad; i++) {
		for (int j = pad; j < paddedImage.cols - pad; j++) {

			int sum = 0;

			for (int kx = -pad; kx <= pad; kx++) {
				for (int ky = -pad; ky <= pad; ky++) {
					sum += (float)paddedImage.at<uchar>(i + kx, j + ky) * kernel.at<double>(kx + pad, ky + pad);
				}
			}
			filter_img.at<double>(i - pad, j - pad) = sum;
			

		}
	}
	
	Mat filter_img_norm;
	normalize(filter_img, filter_img_norm, 0, 255, NORM_MINMAX, CV_64F);
	filter_img_norm.convertTo(filter_img_norm, CV_8UC1);


	imshow(namewindow, filter_img_norm);
	waitKey(0);

	return filter_img;

}

// exercise 5
Mat sobelEdges(const string& imageName) {
    Mat im = imread(imageName, IMREAD_GRAYSCALE);

    if (im.empty()) {
        cout << "Could not open or find the image!" << endl;
        return im;
    }

    Mat gradX, gradY;
    Sobel(im, gradX, CV_16S, 1, 0, 3);
    Sobel(im, gradY, CV_16S, 0, 1, 3);

    Mat imageX, imageY;
    convertScaleAbs(gradX, imageX);
    convertScaleAbs(gradY, imageY);

    Mat magnitudeImage;
    gradX.convertTo(gradX, CV_32F);
    gradY.convertTo(gradY, CV_32F);
    magnitude(gradX, gradY, magnitudeImage);
    normalize(magnitudeImage, magnitudeImage, 0, 255, NORM_MINMAX, CV_8U);
    
    Mat tempImage, combinedImage;
    hconcat(imageX, imageY, tempImage);
    hconcat(tempImage, magnitudeImage, combinedImage);

    imshow("Sobel Edges", combinedImage);
    waitKey(0);

    return magnitudeImage;
}

// exercise 6
Mat laplacianEdges(const string& imageName) {
    Mat im = imread(imageName, IMREAD_GRAYSCALE);

    if (im.empty()) {
        cout << "Could not open or find the image!" << endl;
        return im;
    }

    Mat laplacianImage;
    Laplacian(im, laplacianImage, CV_16S, 3);
    convertScaleAbs(laplacianImage, laplacianImage);

    Mat combinedImage;
    hconcat(im, laplacianImage, combinedImage);

    imshow("Laplacian Edges", combinedImage);
    waitKey(0);

    return laplacianImage;
}

int main() {
    int number;

    cout << "Exercise: ";
    cin >> number;

    switch (number)
    {
    case 1: {
        int kernelSize;

        cout << "Enter kernel size: ";
        cin >> kernelSize;

        Mat filteredImage = meanFilter("WS2/head_saltpepper_noise.png", kernelSize);
        break;
    }

    case 2: {
        int kernelSize;

        cout << "Enter kernel size: ";
        cin >> kernelSize;

        Mat filteredImage = medianFilter("WS2/head_saltpepper_noise.png", kernelSize);
        break;
    }

    case 3: {
        int kernel;
        int sigma;

		cout << "Enter kernel size: ";
		cin >> kernel;
		cout << "Enter sigma size: ";
		cin >> sigma;

		Mat Gauss = GaussianKernel(kernel, sigma);

		cout << "Gaussian Kernel:\n" << Gauss << endl;
        break;
    }

    case 4: {
        int kernel;
        int sigma;

        cout << "Enter kernel size: ";
        cin >> kernel;
        cout << "Enter sigma size: ";
        cin >> sigma;

        Mat Gauss = GaussianKernel(kernel, sigma);
        Mat filteredImage = ConvFilter("WS2/head_saltpepper_noise.png", Gauss);
        
        break;
    }

    case 5: {
        Mat edges = sobelEdges("WS2/head_clean.png");
    
        break;
    }

    case 6: {
        Mat edges = laplacianEdges("WS2/head_clean.png");
        break;
    }

    default:
        break;
    }

    return 0;
}