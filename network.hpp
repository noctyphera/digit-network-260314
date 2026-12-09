#ifndef NETWORK_HPP
#define NETWORK_HPP

const int IMAGE_SIZE = 28;
const int PIXEL_COUNT = IMAGE_SIZE * IMAGE_SIZE;
const int HIDDEN_COUNT = 16;
const int DIGIT_COUNT = 10;

struct Example {
    int label;
    float pixels[PIXEL_COUNT];
};

class NeuralNetwork {
private:
    float hiddenWeights[HIDDEN_COUNT][PIXEL_COUNT];
    float outputWeights[DIGIT_COUNT][HIDDEN_COUNT];
    float hiddenBiases[HIDDEN_COUNT];
    float outputBiases[DIGIT_COUNT];

    void calculateOutputs(const Example& image, float hidden[], float probabilities[]) const;

public:
    NeuralNetwork();
    int predict(const Example& image) const;
    int predict(const Example& image, float probabilities[]) const;
    void train(const Example& image, float learningRate = 0.01f);
};

#endif
