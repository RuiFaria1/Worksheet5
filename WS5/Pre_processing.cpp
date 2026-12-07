#include <opencv2/opencv.hpp>
#include <iostream>
#include <direct.h>
#include <cerrno>

using namespace std;
using namespace cv;


//example of function for preprocessing
Mat Preprocessing1_meanfilter(Mat im, int kernelSize){ 

	int pad = kernelSize / 2;
	Mat paddedImage;

	// Add padding to the input image
	copyMakeBorder(im, paddedImage, pad, pad, pad, pad, BORDER_CONSTANT);

	Mat filter_img(im.rows, im.cols, CV_8UC1, Scalar(0));

	for (int i = pad; i < paddedImage.rows - pad; i++) {
		for (int j = pad; j < paddedImage.cols - pad; j++) {
			int sum = 0;
			for (int kx = -pad; kx <= pad; kx++) {
				for (int ky = -pad; ky <= pad; ky++) {
					sum += paddedImage.at<uchar>(i + kx, j + ky);
				}
			}
			filter_img.at<uchar>(i - pad, j - pad) = static_cast <int>(round(float(sum) / (kernelSize * kernelSize)));
		}
	}
	return filter_img;
}

/*
//add selected functions for preprocessing
//function for preprocessing
Mat Preprocessing2_XXX(const string& imagename) {
}

//function for preprocessing
Mat Preprocessing3_XXX(const string& imagename) {
}

//...
*/

int main() {

	// folders' paths
	string img_type = "imgs_mean"; //!!!!!!!!!!alterar para o preprocessamento pretendido

	string inputFolder_train = ".\\Dataset\\train_val\\imgs\\";
	string outputFolder_train = ".\\Dataset\\train_val\\" + img_type + "\\";

	string inputFolder_test = ".\\Dataset\\test\\imgs\\";
	string outputFolder_test = ".\\Dataset\\test\\" + img_type + "\\";

	// Create output folders if it does not exist
	if (_mkdir(outputFolder_train.c_str()) == 0) { cout << "Pasta criada com sucesso.\n"; }
	else if (errno == EEXIST) { cout << "A pasta já existe.\n"; }
	else { cerr << "Erro ao criar a pasta.\n";	}

	if (_mkdir(outputFolder_test.c_str()) == 0) { cout << "Pasta criada com sucesso.\n"; }
	else if (errno == EEXIST) { cout << "A pasta já existe.\n"; }
	else { cerr << "Erro ao criar a pasta.\n"; }

	// Iterate through all files in the input train folder
	vector<String> imageFiles_train;
	glob(inputFolder_train + "*", imageFiles_train, false);

	cout << imageFiles_train.size() << endl;

	for (const auto& file : imageFiles_train) {
		cout << "lol" << endl;
		// Read image
		Mat image = imread(file, IMREAD_GRAYSCALE);

		if (image.empty()) {
			cout << "Could not read image " << endl;
			continue;
		}

		// Apply processing function
		Mat image_processed = Preprocessing1_meanfilter(image, 5); // !!!!!!!!!!!!!alterar para o preprocessamento pretendido

		// Extract filename
		size_t pos = file.find_last_of("/\\");
		string filename = file.substr(pos + 1);

		// Save processed image
		imwrite(outputFolder_train + filename, image_processed);

		cout << "Processed: " << filename << endl;
	}

	// Iterate through all files in the input test folder
	vector<String> imageFiles_test;
	glob(inputFolder_test + "*", imageFiles_test, false);

	for (const auto& file : imageFiles_test) {

		// Read image
		Mat image = imread(file, IMREAD_GRAYSCALE);

		if (image.empty()) {
			cout << "Could not read image " << endl;
			continue;
		}

		// Apply processing function
		Mat image_processed = Preprocessing1_meanfilter(image, 5); // !!!!!!!!!!!!!alterar para o preprocessamento pretendido

		// Extract filename
		size_t pos = file.find_last_of("/\\");
		string filename = file.substr(pos + 1);

		// Save processed image
		imwrite(outputFolder_test + filename, image_processed);

		cout << "Processed: " << filename << endl;
	}

	return 0;
}


/* // SECTION FOR PREPROCESSING ANALYSIS

// Nesta secção, para cada método de processamento aplicado, deverá ser apresentada uma breve descrição e análise, 
// identificando os parâmetros e valores utilizados. 
// Deverá ainda ser justificada a escolha de cada método, explicando a sua finalidade 
// e o contributo esperado para a melhoria da qualidade das imagens ou para as etapas seguintes do trabalho.

*/

