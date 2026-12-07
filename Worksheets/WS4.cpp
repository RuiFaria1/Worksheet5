#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <iostream>
#include <string>

using namespace std;
using namespace cv;

Mat erosion(Mat image, Mat se) {
    Mat eroded;
    erode(image, eroded, se);
    return eroded;
}

Mat dilation(Mat image, Mat se) {
    Mat dilated;
    dilate(image, dilated, se);
    return dilated;
}

Mat opening(Mat image, Mat se) {
    Mat openned, eroded;
    erode(image, eroded, se);
    dilate(eroded, openned, se);
    return openned;
}

Mat closing(Mat image, Mat se) {
    Mat closed, dilated;
    dilate(image, dilated, se);
    erode(dilated, closed, se);
    return closed;
}

void processBinaryImage() {
    Mat im = imread("image.png", IMREAD_GRAYSCALE);

    if (im.empty()) {
        cout << "Could not open or find the image" << endl;
        return;
    }

    Mat se_c = getStructuringElement(MORPH_RECT, Size(3, 3));
    Mat closed = closing(im, se_c);

    Mat se_o1 = getStructuringElement(MORPH_RECT, Size(10, 3));
    Mat opened = opening(closed, se_o1);

    Mat se_o2 = getStructuringElement(MORPH_RECT, Size(3, 10));
    Mat opened2 = opening(closed, se_o2);

    Mat se_o3 = getStructuringElement(MORPH_RECT, Size(10, 10));
    Mat opened3 = opening(closed, se_o3);

    Mat combinedImage1;
	hconcat(im, opened, combinedImage1);
	imshow("horizontal", combinedImage1);
	waitKey(0);

	Mat combinedImage2;
	hconcat(im, opened2, combinedImage2);
	imshow("vertical", combinedImage2);
	waitKey(0);

	Mat combinedImage3;
	hconcat(im, opened3, combinedImage3);
	imshow("square", combinedImage3);
	waitKey(0);
}

struct properties {
	int area = 0;
	int width = 0;
	int height = 0;
	int cx = 0;
	int cy = 0;
};

vector<properties> CalculateProperties(Mat im) {

	vector<properties> propertiesIm;

	Mat labels, stats, centroids;
	int numLabels = connectedComponentsWithStats(im, labels, stats, centroids);

	Mat labelsU;
	labels.convertTo(labelsU, CV_8U);
	Mat coloredImage;
	applyColorMap(labelsU * (255 / numLabels), coloredImage, COLORMAP_JET);

	for (int i = 1; i < numLabels; ++i) { //exclude background

		properties Bean;

		Bean.area = stats.at<int>(i, CC_STAT_AREA);
		Bean.width = stats.at<int>(i, CC_STAT_WIDTH);
		Bean.height = stats.at<int>(i, CC_STAT_HEIGHT);

		Point2d centroid(centroids.at<double>(i, 0), centroids.at<double>(i, 1));

		Bean.cx = centroid.x;
		Bean.cy = centroid.y;

		propertiesIm.push_back(Bean);

		putText(coloredImage, std::to_string(i), Point(centroid.x, centroid.y), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(255, 255, 255), 1);
	}


	imshow("labels", coloredImage);

	int  i = 1;
	for (const auto& bean : propertiesIm) {
		cout << "________________________" << endl;
		cout << "Label :" << i << endl;
		cout << "area: " << bean.area << endl;
		cout << "width: " << bean.width << endl;
		cout << "height: " << bean.height << endl;
		cout << "cx: " << bean.cx << endl;
		cout << "cy: " << bean.cy << endl;
		i = i + 1;
	}

	return propertiesIm;
}

void processBeans() {

	Mat im = imread("beans.png", IMREAD_GRAYSCALE);

	if (im.empty()) {
		cout << "Could not open or find the image";
	}

	Mat binarized;
	threshold(im, binarized, 100, 255, THRESH_BINARY_INV);

	Mat se = getStructuringElement(MORPH_ELLIPSE, cv::Size(10, 10));

	Mat m_open = opening(binarized, se);
	Mat m_clse = closing(m_open, se);

	vector<properties> props = CalculateProperties(m_clse);

	//imshow("binarized", m_clse);
	//waitKey(0);

	waitKey(0);
}

void processCoins() {
	Mat im = imread("WS4/coins.png", IMREAD_GRAYSCALE);

	if (im.empty()) {
		cout << "Could not open or find the image" << endl;
		return;
	}

	// O blur mediano elimina as pequenas manchas escuras no fundo
	// depois de binariza, as moedas são escuras num fundo claro -> Otsu invertido
	Mat binarized;
	medianBlur(im, binarized, 7);
	threshold(binarized, binarized, 0, 255, THRESH_BINARY_INV | THRESH_OTSU);

	// Uma erosão grande remove os contactos entre moedas que se tocam e elimina o ruído
	Mat eroded = erosion(binarized, getStructuringElement(MORPH_ELLIPSE, Size(81, 81)));

	// Cada região restante é uma moeda
	Mat labels, stats, centroids;
	int n = connectedComponentsWithStats(eroded, labels, stats, centroids);
	int coins = n - 1; // -1 para o fundo

	cout << "Number of coins: " << coins << endl;

	// Desenha um ponto e numero no centroid de cada moeda
	Mat result;
	cvtColor(im, result, COLOR_GRAY2BGR);
	for (int i = 1; i < n; i++) {
		Point c(cvRound(centroids.at<double>(i, 0)), cvRound(centroids.at<double>(i, 1)));
		circle(result, c, 8, Scalar(0, 0, 255), FILLED);
		putText(result, to_string(i), c + Point(10, -10), FONT_HERSHEY_SIMPLEX, 0.9, Scalar(0, 255, 0), 2);
	}
	putText(result, "Coins: " + to_string(coins), Point(20, 50), FONT_HERSHEY_SIMPLEX, 1.5, Scalar(0, 0, 255), 3);

	imshow("Binarized", binarized);
	imshow("Eroded", eroded);
	imshow("Result", result);
	waitKey(0);
}

int main() {
    int number;

    cout << "Exercise: ";
    cin >> number;

    switch (number) {
        case 1:
        processBinaryImage();

        break;

        case 2:
        processBeans();

        break;

        case 3:
        processCoins();
        
        break;

        default:
        break;

    }
}