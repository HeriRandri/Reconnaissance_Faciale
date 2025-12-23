#include <opencv2/opencv.hpp>
#include <opencv2/objdetect.hpp>
#include <iostream>
#include <vector>

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "DÉTECTION FACIALE - OPENCV 4" << std::endl;
    std::cout << "========================================" << std::endl;
    
    // 1. CHARGER LE CLASSIFIEUR
    cv::CascadeClassifier face_cascade;
    
    if (!face_cascade.load(cv::samples::findFile("haarcascade_frontalface_default.xml"))) {
        std::cerr << "ERREUR : Chargement du classifieur échoué !" << std::endl;
        std::cerr << "Télécharge le fichier :" << std::endl;
        std::cerr << "https://raw.githubusercontent.com/opencv/opencv/master/data/haarcascades/haarcascade_frontalface_default.xml" << std::endl;
        return -1;
    }
    
    std::cout << "✓ Classifieur chargé" << std::endl;
    
    // 2. OUVRIR LA CAMÉRA
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "ERREUR : Caméra introuvable" << std::endl;
        return -1;
    }
    
    // Configuration
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 640);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 480);
    
    std::cout << "✓ Caméra configurée" << std::endl;
    
    cv::namedWindow("Détection Faciale", cv::WINDOW_NORMAL);
    cv::resizeWindow("Détection Faciale", 800, 600);
    
    cv::Mat frame, gray;
    std::vector<cv::Rect> faces;
    
    int color_index = 0;
    std::vector<cv::Scalar> colors = {
        cv::Scalar(255, 0, 0),   // Rouge
        cv::Scalar(0, 255, 0),   // Vert
        cv::Scalar(0, 0, 255),   // Bleu
        cv::Scalar(255, 255, 0), // Cyan
        cv::Scalar(255, 0, 255), // Magenta
        cv::Scalar(0, 255, 255)  // Jaune
    };
    
    std::cout << "\nCommandes :" << std::endl;
    std::cout << "  ESC = Quitter" << std::endl;
    std::cout << "  S   = Sauvegarder" << std::endl;
    std::cout << "  C   = Changer couleur" << std::endl;
    std::cout << "  +/- = Sensibilité" << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    double scale_factor = 1.1;
    int min_neighbors = 3;
    
    while (true) {
        cap >> frame;
        if (frame.empty()) break;
        
        // Conversion en niveaux de gris
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        cv::equalizeHist(gray, gray);
        
        // Détection
        face_cascade.detectMultiScale(gray, faces, scale_factor, 
                                     min_neighbors, 0, cv::Size(30, 30));
        
        // Dessiner les rectangles
        for (size_t i = 0; i < faces.size(); i++) {
            cv::rectangle(frame, faces[i], colors[color_index % colors.size()], 2);
            
            // Numéroter
            cv::putText(frame, 
                       std::to_string(i + 1), 
                       cv::Point(faces[i].x + 5, faces[i].y - 5),
                       cv::FONT_HERSHEY_SIMPLEX, 0.5, 
                       colors[(color_index + 1) % colors.size()], 1);
        }
        
        // Afficher le compteur
        std::string counter = "Visages: " + std::to_string(faces.size());
        cv::putText(frame, counter, cv::Point(10, 30), 
                   cv::FONT_HERSHEY_DUPLEX, 0.8, cv::Scalar(0, 255, 255), 2);
        
        // Instructions
        cv::putText(frame, "ESC=Quitter  S=Sauver  C=Couleur  +/-=Sensibilite",
                   cv::Point(10, frame.rows - 10), 
                   cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(150, 150, 255), 1);
        
        cv::imshow("Détection Faciale", frame);
        
        // Gestion touches
        int key = cv::waitKey(1);
        
        if (key == 27) break;
        else if (key == 's' || key == 'S') {
            static int save_count = 0;
            std::string filename = "face_detect_" + std::to_string(save_count++) + ".jpg";
            cv::imwrite(filename, frame);
            std::cout << "Sauvegardé : " << filename << std::endl;
        }
        else if (key == 'c' || key == 'C') {
            color_index++;
            std::cout << "Couleur : " << (color_index % colors.size() + 1) 
                     << "/" << colors.size() << std::endl;
        }
        else if (key == '+') {
            scale_factor += 0.05;
            if (scale_factor > 2.0) scale_factor = 2.0;
            std::cout << "Sensibilité : " << scale_factor << std::endl;
        }
        else if (key == '-') {
            scale_factor -= 0.05;
            if (scale_factor < 1.05) scale_factor = 1.05;
            std::cout << "Sensibilité : " << scale_factor << std::endl;
        }
    }
    
    cap.release();
    cv::destroyAllWindows();
    
    std::cout << "\n=== PROGRAMME TERMINÉ ===" << std::endl;
    
    return 0;
}