#include "network.hpp"
#include <cmath>
#include <cstdlib>

using namespace std;

float randomWeight() {
    return 0.1f * (float(rand()) / float(RAND_MAX)) - 0.05f;
}

NeuralNetwork::NeuralNetwork() {
    for (int neuron = 0; neuron < HIDDEN_COUNT; neuron++) {
        hiddenBiases[neuron] = 0.1f;
        for (int pixel = 0; pixel < PIXEL_COUNT; pixel++) {
            hiddenWeights[neuron][pixel] = randomWeight();
        }
    }

    for (int digit = 0; digit < DIGIT_COUNT; digit++) {
        outputBiases[digit] = 0.0f;
        for (int neuron = 0; neuron < HIDDEN_COUNT; neuron++) {
            outputWeights[digit][neuron] = randomWeight();
        }
    }
}

void NeuralNetwork::calculateOutputs(const Example& image, float hidden[],
                                     float probabilities[]) const {
    for (int neuron = 0; neuron < HIDDEN_COUNT; neuron++) {
        float total = hiddenBiases[neuron];
        for (int pixel = 0; pixel < PIXEL_COUNT; pixel++) {
            total += image.pixels[pixel] * hiddenWeights[neuron][pixel];
        }

        if (total < 0.0f) {
            total = 0.0f;
        }
        hidden[neuron] = total;
    }

    for (int digit = 0; digit < DIGIT_COUNT; digit++) {
        float total = outputBiases[digit];
        for (int neuron = 0; neuron < HIDDEN_COUNT; neuron++) {
            total += hidden[neuron] * outputWeights[digit][neuron];
        }
        probabilities[digit] = total;
    }

    float largest = probabilities[0];
    for (int digit = 1; digit < DIGIT_COUNT; digit++) {
        if (probabilities[digit] > largest) {
            largest = probabilities[digit];
        }
    }

    float sum = 0.0f;
    for (int digit = 0; digit < DIGIT_COUNT; digit++) {
        probabilities[digit] = exp(probabilities[digit] - largest);
        sum += probabilities[digit];
    }
    for (int digit = 0; digit < DIGIT_COUNT; digit++) {
        probabilities[digit] /= sum;
    }
}

int NeuralNetwork::predict(const Example& image) const {
    float probabilities[DIGIT_COUNT];
    return predict(image, probabilities);
}

int NeuralNetwork::predict(const Example& image, float probabilities[]) const {
    float hidden[HIDDEN_COUNT];
    calculateOutputs(image, hidden, probabilities);

    int bestDigit = 0;
    for (int digit = 1; digit < DIGIT_COUNT; digit++) {
        if (probabilities[digit] > probabilities[bestDigit]) {
            bestDigit = digit;
        }
    }
    return bestDigit;
}

void NeuralNetwork::train(const Example& image, float learningRate) {
    float hidden[HIDDEN_COUNT];
    float probabilities[DIGIT_COUNT];
    float outputErrors[DIGIT_COUNT];
    float hiddenErrors[HIDDEN_COUNT];
    calculateOutputs(image, hidden, probabilities);

    for (int digit = 0; digit < DIGIT_COUNT; digit++) {
        float target = 0.0f;
        if (digit == image.label) {
            target = 1.0f;
        }
        outputErrors[digit] = probabilities[digit] - target;
    }

    for (int neuron = 0; neuron < HIDDEN_COUNT; neuron++) {
        hiddenErrors[neuron] = 0.0f;
        if (hidden[neuron] > 0.0f) {
            for (int digit = 0; digit < DIGIT_COUNT; digit++) {
                hiddenErrors[neuron] += outputErrors[digit] * outputWeights[digit][neuron];
            }
        }
    }

    for (int digit = 0; digit < DIGIT_COUNT; digit++) {
        for (int neuron = 0; neuron < HIDDEN_COUNT; neuron++) {
            outputWeights[digit][neuron] -= learningRate * outputErrors[digit] * hidden[neuron];
        }
        outputBiases[digit] -= learningRate * outputErrors[digit];
    }

    for (int neuron = 0; neuron < HIDDEN_COUNT; neuron++) {
        for (int pixel = 0; pixel < PIXEL_COUNT; pixel++) {
            hiddenWeights[neuron][pixel] -= learningRate * hiddenErrors[neuron] * image.pixels[pixel];
        }
        hiddenBiases[neuron] -= learningRate * hiddenErrors[neuron];
    }
}
