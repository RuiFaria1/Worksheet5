#include <opencv2/opencv.hpp>
#include <iostream>

using namespace std;
using namespace cv;

//add functions/pipeline for posprocessing
Mat Posprocessing(Mat prediction) {
    
    Mat processed;

    //apply posprocessing
    // ...

    return processed;
}

//add functions to calculate metrics

struct SegmentationMetrics
{
    double accuracy;
    double precision;
    double recall;
    double dice;
    double iou;
};

SegmentationMetrics Metrics(Mat mask, Mat prediction_posprocessed) {

    SegmentationMetrics metrics = {};
    // calculate metrics
    // ... add to variable metrics

    return metrics;
}

int main()
{
    // 1. Load image
    // type of images e.g. imgs (originais), imgs_median (with median processing)
    string img_type = "imgs_mean"; // #!!!!!!!!!!!!!!! TROCAR CONSOANTE A PASTA (PREPROCESSAMENTO) USADA

    Mat image = imread(".\\Dataset\\test\\" + img_type + "\\2ae3e6e6-7482-4ab8-ad73-b530b5c2ee3b_img.png", IMREAD_GRAYSCALE);
    Mat mask_ground_truth = imread(".\\Dataset\\test\\labels\\2ae3e6e6-7482-4ab8-ad73-b530b5c2ee3b_label.png", IMREAD_GRAYSCALE);

    if (image.empty()) {
        std::cout << "Error loading image!" << std::endl;
        return -1;
    }

    // 2. Preprocessing
    Mat resized, normalized;

    resize(image, resized, Size(256, 256));
    resized.convertTo(normalized, CV_32F, 1.0 / 255.0);

    // 3. Load ONNX model
    dnn::Net net = dnn::readNetFromONNX(".\\models\\best_unet_imgs.onnx");

    // 4. Prepare input tensor
    Mat blob = dnn::blobFromImage(
        normalized,
        1.0,
        Size(256, 256),
        Scalar(),
        false,
        false
    );

    // 5. Run inference
    net.setInput(blob);
    Mat prediction = net.forward();
    Mat prediction_image(256, 256, CV_32F, prediction.ptr<float>());

    // 6. Apply sigmoid
    Mat probability(256, 256, CV_32F);

    for (int y = 0; y < 256; y++)
    {
        for (int x = 0; x < 256; x++)
        {
            float value = prediction_image.at<float>(y, x);
            probability.at<float>(y, x) = 1.0f / (1.0f + exp(-value));
        }
    }

    // 7. Apply threshold
    Mat final_prediction;
    threshold(probability, final_prediction, 0.5, 255, THRESH_BINARY);
    final_prediction.convertTo(final_prediction, CV_8U);

    // 8. Display results
    Mat results;
    hconcat(resized, mask_ground_truth, results);
    hconcat(results, final_prediction, results);

    imshow("Cell Segmentation", results);

    // 9. Apply posprocessing
    Mat pos_processed = Posprocessing(final_prediction);
    imshow("Cell", pos_processed);

    // 10. Metrics
    SegmentationMetrics metrics_prediction = Metrics(mask_ground_truth,final_prediction);
    SegmentationMetrics metrics_posprocessed = Metrics(mask_ground_truth, pos_processed);

    waitKey(0);

    return 0;
}

/* // SECTION FOR DEEP lEARNING AND POSPROCESSING ANALYSIS

// Nesta sec��o, dever�o analisar os resultados da segmenta��o, 
// comparar as t�cnicas de pr� e p�s-processamento e avaliar o seu impacto na qualidade da segmenta��o
//justificando as op��es e os par�metros utilizados.

*/

