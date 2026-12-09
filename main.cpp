#include "network.hpp"
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

const int MAX_IMAGES = 60000;
Example examples[MAX_IMAGES];

bool parseNumber(string text, int& value);
bool loadImages(string path, int& count);
void shuffleImages(Example images[], int count);
double calculateAccuracy(const NeuralNetwork& network, const Example images[], int count);
void showImage(const Example& image);
void showPrediction(const NeuralNetwork& network, const Example images[], int index);
void browseImages(const NeuralNetwork& network, const Example images[], int count);

int main(int argc, char* argv[]) {
    string path = "train.csv";
    int epochs = 5;
    int firstIndex = 666;

    if (argc > 4) {
        cerr << "Usage: " << argv[0] << " [train.csv] [epochs=5] [validation_index=666]\n";
        return 1;
    }
    if (argc >= 2) {
        path = argv[1];
    }
    if (argc >= 3) {
        if (!parseNumber(argv[2], epochs) || epochs < 1) {
            cerr << "Epochs must be a positive whole number.\n";
            return 1;
        }
    }

    int imageCount = 0;
    if (!loadImages(path, imageCount)) {
        return 1;
    }

    srand(1401);
    shuffleImages(examples, imageCount);
    int trainingCount = imageCount * 4 / 5;
    int validationCount = imageCount - trainingCount;
    Example* validation = examples + trainingCount;

    if (firstIndex >= validationCount) {
        firstIndex = validationCount - 1;
    }
    if (argc == 4) {
        if (!parseNumber(argv[3], firstIndex) || firstIndex >= validationCount) {
            cerr << "Validation index must be from 0 to " << validationCount - 1 << ".\n";
            return 1;
        }
    }

    NeuralNetwork network;
    cout << fixed << setprecision(2);
    cout << trainingCount << " training images, " << validationCount << " validation images\n";

    for (int epoch = 0; epoch < epochs; epoch++) {
        shuffleImages(examples, trainingCount);
        for (int i = 0; i < trainingCount; i++) {
            network.train(examples[i]);
        }
        cout << "Epoch " << epoch + 1 << "/" << epochs << " | training accuracy "
                  << calculateAccuracy(network, examples, trainingCount) << "%" << endl;
    }

    double accuracy = calculateAccuracy(network, validation, validationCount);
    cout << "Validation accuracy: " << accuracy << "%\n";
    showPrediction(network, validation, firstIndex);
    browseImages(network, validation, validationCount);
    return 0;
}

bool parseNumber(string text, int& value) {
    istringstream input(text);
    char extra;
    if (!(input >> value) || value < 0) {
        return false;
    }
    if (input >> extra) {
        return false;
    }
    return true;
}

bool loadImages(string path, int& count) {
    ifstream file(path);
    if (!file) {
        cerr << "Cannot open " << path << "\n";
        return false;
    }

    string line;
    getline(file, line);

    count = 0;
    while (count < MAX_IMAGES && getline(file, line)) {
        istringstream row(line);
        row >> examples[count].label;

        for (int pixel = 0; pixel < PIXEL_COUNT; pixel++) {
            char comma;
            int brightness;
            row >> comma >> brightness;
            examples[count].pixels[pixel] = brightness / 255.0f;
        }
        count++;
    }
    return true;
}

void shuffleImages(Example images[], int count) {
    for (int i = count - 1; i > 0; i--) {
        int other = rand() % (i + 1);
        Example temporary = images[i];
        images[i] = images[other];
        images[other] = temporary;
    }
}

double calculateAccuracy(const NeuralNetwork& network, const Example images[], int count) {
    int correct = 0;
    for (int i = 0; i < count; i++) {
        if (network.predict(images[i]) == images[i].label) {
            correct++;
        }
    }
    return 100.0 * correct / count;
}

void showImage(const Example& image) {
    const char shades[] = " .:-=+*#%@";
    for (int row = 0; row < IMAGE_SIZE; row++) {
        for (int column = 0; column < IMAGE_SIZE; column++) {
            int pixel = row * IMAGE_SIZE + column;
            int shade = int(image.pixels[pixel] * 9);
            cout << shades[shade] << shades[shade];
        }
        cout << '\n';
    }
}

void showPrediction(const NeuralNetwork& network, const Example images[], int index) {
    float probabilities[DIGIT_COUNT];
    int guess = network.predict(images[index], probabilities);
    cout << "Validation image " << index << " | predicted " << guess
              << " | actual " << images[index].label
              << " | model probability " << probabilities[guess] * 100 << "%\n";
    showImage(images[index]);
}

void browseImages(const NeuralNetwork& network, const Example images[], int count) {
    string input;
    do {
        cout << "Validation index (0-" << count - 1 << ", q to quit): ";
        if (!getline(cin, input)) {
            break;
        }
        if (input == "q" || input == "quit") {
            break;
        }
        if (input.empty()) {
            continue;
        }

        int index;
        if (!parseNumber(input, index) || index >= count) {
            cout << "Enter a whole number from 0 to " << count - 1 << ".\n";
            continue;
        }
        showPrediction(network, images, index);
    } while (true);
}

