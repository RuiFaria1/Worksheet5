#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <iostream>

using namespace std;
using namespace cv;

Mat Threshold(Mat im, int thresholdType) {
    Mat thOut(im.rows, im.cols, CV_8UC1, Scalar(0));

    switch (thresholdType) {
    // Manual Thresholding
    case 1:
        int thresholdValue;

        cout << "Enter threshold value: ";
        cin >> thresholdValue;

        threshold(im, thOut, thresholdValue, 255, THRESH_BINARY_INV);

        imshow("tH", thOut);
        waitKey(0);

        break;

    // Mean Thresholding
    case 2: {
        Scalar meanImage = mean(im);
        threshold(im, thOut, meanImage[0], 255, THRESH_BINARY_INV);

        imshow("tH", thOut);
        waitKey(0);

        break;
    }
    // Otsu Thresholding
    case 3:
        threshold(im, thOut, 0, 255, THRESH_BINARY_INV | THRESH_OTSU);

        imshow("tH", thOut);
        waitKey(0);

        break;

    // Adaptive Thresholding
    case 4:
        adaptiveThreshold(im, thOut, 255, ADAPTIVE_THRESH_MEAN_C, THRESH_BINARY_INV, 151, 10);

        imshow("tH", thOut);
        waitKey(0);

        break;

    default:
        break;
    }

    return thOut;
}


void Evaluate(Mat seg, Mat gt) {
    int total = seg.rows * seg.cols;

    int TP = countNonZero(seg & gt);    // True Positive
    int FP = countNonZero(seg & ~gt);   // False Positive
    int FN = countNonZero(~seg & gt);   // False Negative
    int TN = total - TP - FP - FN;               // True Negative

    double dice         = (double) (2 * TP) / (2 * TP + FP + FN);
    double accuracy     = (double) (TP + TN) / total;
    double recall       = (double) TP / (TP + FN);
    double precision    = (double) TP / (TP + FP);
    double iou          = (double) TP / (TP + FN + FP);

    cout << "TP: " << TP << "  FP: " << FP << "  FN: " << FN << "  TN: " << TN << endl;
    cout << "Dice: " << dice << endl;
    cout << "Accuracy: " << accuracy << endl;
    cout << "Recall: " << recall << endl;
    cout << "Precision: " << precision << endl;
    cout << "IoU: " << iou << endl;
}

/*
Os métodos automáticos detetam todos os feijões, mas também pega píxeis adicionais. Os métodos 
Mean, Otsu e adaptativo apresentam todos uma taxa de recuperação próxima de 1.0, mas com muitos 
falsos positivos. A maioria destes são provavelmente as sombras dos feijões. Assim, a precisão, 
o Dice e o IoU diminuem.

O Otsu foi o melhor metodo automatico, e o Adaptative Thresholding foi o pior. O Manual testado
com um threshold de 50 teve o melhor resultado para esta imagem.
*/

int main() {
    int number;

    cout << "Exercise: ";
    cin >> number;

    switch (number) {
        case 1: {
            int thresholdType;

            cout << "Enter threshold type (1-4): ";
            cin >> thresholdType;

            Mat im = imread("WS3/beans.png", IMREAD_GRAYSCALE);
            if (im.empty()) {
                cout << "Could not open or find the image" << endl;
                return -1;
            }

            Threshold(im, thresholdType);
            waitKey(0);

            break;
        }

        case 2: {
            Mat im = imread("WS3/beans.png", IMREAD_GRAYSCALE);
            Mat gt = imread("WS3/beans_ground_truth.png", IMREAD_GRAYSCALE);
            
            if (im.empty() || gt.empty()) {
                cout << "Could not open or find the image" << endl;
                return -1;
            }
            
            threshold(gt, gt, 127, 255, THRESH_BINARY);

            for (int i = 1; i <= 4; i++) {
                Mat seg = Threshold(im, i);

                cout << endl << "Threshold type " << i << ":" << endl;
                Evaluate(seg, gt);
            }

            break;
        }

        default:
            break;
    }

}