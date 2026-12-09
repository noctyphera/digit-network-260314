# DigitNet

A simple C++ university project that recognizes handwritten digits from 0 to 9.

The program reads 28 × 28 images from `train.csv`, uses 80% for training and 20% for validation, and trains a small neural network. It then shows its accuracy and lets you browse images in the terminal. Each image is drawn using text characters, with the predicted digit and the correct label above it.

## What you need

- A C++ compiler that supports C++11, such as Clang or GCC.
- `make` if you want to use the Makefile.
- `train.csv` in the project folder.

The CSV needs a header row. Each following row must contain a digit label and 784 pixel values from 0 to 255. The program assumes the CSV is correct and contains at least two images.

## Compile

Open a terminal in the project folder and run:

```sh
make
```

The Makefile uses `clang++`. You can also compile directly without Make:

```sh
c++ -std=c++11 -O2 main.cpp network.cpp -o digit-nn
```

## Run

```sh
./digit-nn
```

By default, this uses `train.csv`, trains for **5 epochs**, and shows validation image **666**. One epoch means processing every training image once.

You can choose the CSV file, epoch count and first image index:

```sh
./digit-nn train.csv 5 0
```

This trains for five epochs and starts with validation image 0.

## Sample inputs

After training, enter an **image index**, not a digit to recognize. With the supplied dataset, the valid indices are 0 to 8399.

| Input | What happens |
| --- | --- |
| `0` | Shows validation image 0 and its prediction. |
| `666` | Shows validation image 666 and its prediction. |
| `abc` or `8400` | Shows the valid range and asks again. |
| `q` or `quit` | Closes the program. |

The network trains again each time you run the program. It does not save its weights or results.

## Example output

These images show recorded terminal output from an example run. Accuracy and predictions can differ on another system.

Training and a correctly recognized digit:

![Training accuracy and prediction of digit 6](assets/readme/training-result.png)

Entering invalid inputs, then choosing image 0:

![Image browser with sample inputs](assets/readme/browse-input.png)
