import pandas as pd
import joblib

def predict_data_structure():
    # Read the C++ usage data
    df = pd.read_csv('user_activity.csv', header=None, names=['add_count', 'remove_count', 'search_count'])

    # Load the trained model
    model = joblib.load('../data_structure_model.pkl')

    # Predict the structure for the first row
    prediction = model.predict(df.iloc[[0]])[0]

    # Write 0 for HybridAgenda, 1 for LiteHybridAgenda
    prediction_index = 0 if prediction == 'HybridAgenda' else 1

    with open("prediction_index.txt", "w") as file:
        file.write(str(prediction_index))


if __name__ == '__main__':
    predict_data_structure()
