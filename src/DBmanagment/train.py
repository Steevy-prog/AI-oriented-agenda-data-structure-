import pandas as pd
from sklearn.tree import DecisionTreeClassifier
import joblib

def train_model():
    # Hardcoded training data
    data = {
        'add_count':    [5, 10, 15, 25, 30, 8 , 12, 0 , 0 ,30,0],
        'remove_count': [5, 10, 5 , 0 , 0 , 0 , 2 , 0 , 0 ,40,20],
        'search_count': [0, 2 , 5 , 0 , 8 , 10, 15, 15, 0 ,0 ,10],
        'data_structure': [
            'LiteHybridAgenda',  # for low to medium usage
            'LiteHybridAgenda',
            'LiteHybridAgenda',
            'HybridAgenda',      # for high add, low remove
            'HybridAgenda',
            'LiteHybridAgenda',
            'HybridAgenda',
            'HybridAgenda',
            'HybridAgenda',
            'HybridAgenda',
            'HybridAgenda'
        ]
    }

    # Create a DataFrame
    df = pd.DataFrame(data)

    # Features and label
    X = df[['add_count', 'remove_count', 'search_count']]
    y = df['data_structure']

    # Train the model
    model = DecisionTreeClassifier()
    model.fit(X, y)

    # Save the model to a file
    joblib.dump(model, 'data_structure_model.pkl')
    print("✅ Model trained and saved as 'data_structure_model.pkl'")

if __name__ == '__main__':
    train_model()