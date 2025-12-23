// #include <opencv2/opencv.hpp>
// #include <iostream>

// int main() {
//     // Ouvrir la caméra
//     cv::VideoCapture cap(0);

//     if (!cap.isOpened()) {
//         std::cerr << "Erreur : impossible d'ouvrir la caméra" << std::endl;
//         return -1;
//     }

//     cv::Mat frame;
//     cv::namedWindow("Ma Webcam", cv::WINDOW_AUTOSIZE);

//     while (true) {
//         cap >> frame;  // Lire une image

//         if (frame.empty()) {
//             std::cerr << "Erreur : image vide" << std::endl;
//             break;
//         }

//         cv::imshow("Ma Webcam", frame);

//         // Quitter si on appuie sur ESC
//         if (cv::waitKey(1) == 27) {  
//             break;
//         }
//     }

//     return 0;
// }
#include <opencv2/opencv.hpp>
#include <iostream>

int main() {
    std::cout << "=== TEST WEBCAM C++ ===" << std::endl;
    std::cout << "Tentative d'ouverture de la webcam..." << std::endl;
    
    // Essaye plusieurs index de caméra
    cv::VideoCapture cap;
    
    // Essaie d'abord 0, puis 1, puis 2...
    for(int i = 0; i < 3; i++) {
        cap.open(i);
        if(cap.isOpened()) {
            std::cout << "✓ Webcam trouvée à l'index " << i << std::endl;
            break;
        }
    }
    
    if (!cap.isOpened()) {
        std::cerr << "✗ ERREUR : Aucune webcam détectée" << std::endl;
        std::cerr << "Vérifie :" << std::endl;
        std::cerr << "1. La webcam est branchée" << std::endl;
        std::cerr << "2. Aucun autre programme ne l'utilise" << std::endl;
        std::cerr << "3. Les drivers sont installés" << std::endl;
        return -1;
    }
    
    cv::Mat frame;
    cv::namedWindow("Ma Webcam", cv::WINDOW_NORMAL);
    
    std::cout << "Appuyez sur :" << std::endl;
    std::cout << "  - ESPACE pour prendre une photo" << std::endl;
    std::cout << "  - ESC pour quitter" << std::endl;
    std::cout << "  - 's' pour sauvegarder" << std::endl;
    
    int photo_count = 0;
    
    while (true) {
        cap >> frame;
        
        if (frame.empty()) {
            std::cerr << "Image vide !" << std::endl;
            break;
        }
        
        // Afficher des infos sur l'image
        cv::putText(frame, 
                   "Appuyez sur ESC pour quitter", 
                   cv::Point(10, 30), 
                   cv::FONT_HERSHEY_SIMPLEX, 
                   0.7, 
                   cv::Scalar(0, 255, 0), 
                   2);
        
        cv::imshow("Ma Webcam", frame);
        
        int key = cv::waitKey(1);
        
        if (key == 27) {  // ESC
            std::cout << "Arrêt demandé" << std::endl;
            break;
        }
        else if (key == 's' || key == 'S') {
            std::string filename = "photo_" + std::to_string(photo_count) + ".jpg";
            cv::imwrite(filename, frame);
            std::cout << "Photo sauvegardée : " << filename << std::endl;
            photo_count++;
        }
        else if (key == ' ') {  // Espace
            cv::Mat snapshot = frame.clone();
            cv::imshow("Snapshot", snapshot);
            std::cout << "Snapshot pris !" << std::endl;
        }
    }
    
    cap.release();
    cv::destroyAllWindows();
    
    std::cout << "=== PROGRAMME TERMINÉ ===" << std::endl;
    return 0;
}