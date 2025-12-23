#include <opencv2/opencv.hpp>
#include <opencv2/highgui/highgui_c.h>
#include <opencv2/imgproc/imgproc_c.h>
#include <stdio.h>
#include <time.h>

int main() {
    printf("========================================\n");
    printf("DÉTECTION FACIALE EN C PUR\n");
    printf("========================================\n\n");
    
    // 1. CHARGER LE CLASSIFIEUR
    printf("[1/5] Chargement du détecteur Haar...\n");
    
    CvHaarClassifierCascade* cascade = cvLoadHaarClassifierCascade(
        "haarcascade_frontalface_default.xml",
        cvSize(30, 30)
    );
    
    if (!cascade) {
        fprintf(stderr, "ERREUR: Impossible de charger le fichier XML!\n");
        fprintf(stderr, "Télécharge-le depuis:\n");
        fprintf(stderr, "https://github.com/opencv/opencv/blob/master/data/haarcascades/haarcascade_frontalface_default.xml\n");
        return -1;
    }
    printf("✓ Classifieur chargé\n");
    
    // 2. OUVRIR LA CAMÉRA
    printf("[2/5] Ouverture de la webcam...\n");
    
    CvCapture* capture = cvCaptureFromCAM(0);
    if (!capture) {
        fprintf(stderr, "ERREUR: Webcam introuvable!\n");
        cvReleaseHaarClassifierCascade(&cascade);
        return -1;
    }
    
    // Configurer la résolution
    cvSetCaptureProperty(capture, CV_CAP_PROP_FRAME_WIDTH, 640);
    cvSetCaptureProperty(capture, CV_CAP_PROP_FRAME_HEIGHT, 480);
    printf("✓ Webcam configurée (640x480)\n");
    
    // 3. CRÉER LA FENÊTRE
    printf("[3/5] Création de la fenêtre...\n");
    cvNamedWindow("Detection Visage C", CV_WINDOW_AUTOSIZE);
    printf("✓ Fenêtre créée\n");
    
    // 4. INITIALISER LE STOCKAGE POUR LA DÉTECTION
    printf("[4/5] Initialisation mémoire...\n");
    CvMemStorage* storage = cvCreateMemStorage(0);
    printf("✓ Mémoire allouée\n");
    
    // 5. DÉMARRER LA DÉTECTION
    printf("[5/5] Démarrage de la détection...\n");
    printf("\n========================================\n");
    printf("COMMANDES :\n");
    printf("  ESC = Quitter\n");
    printf("  S   = Sauvegarder\n");
    printf("  C   = Changer couleur\n");
    printf("========================================\n\n");
    
    IplImage* frame = NULL;
    IplImage* gray = NULL;
    int frame_count = 0;
    int face_count_total = 0;
    int color_index = 0;
    int photo_saved = 0;
    
    // Couleurs pour les rectangles
    CvScalar colors[] = {
        CV_RGB(255, 0, 0),    // Rouge
        CV_RGB(0, 255, 0),    // Vert
        CV_RGB(0, 0, 255),    // Bleu
        CV_RGB(255, 255, 0),  // Cyan
        CV_RGB(255, 0, 255),  // Magenta
        CV_RGB(0, 255, 255)   // Jaune
    };
    int num_colors = sizeof(colors) / sizeof(colors[0]);
    
    while (1) {
        // Capturer une image
        frame = cvQueryFrame(capture);
        if (!frame) {
            fprintf(stderr, "ERREUR: Frame vide!\n");
            break;
        }
        
        frame_count++;
        
        // Créer une image en niveaux de gris
        gray = cvCreateImage(cvGetSize(frame), IPL_DEPTH_8U, 1);
        cvCvtColor(frame, gray, CV_BGR2GRAY);
        cvEqualizeHist(gray, gray);  // Améliorer le contraste
        
        // DÉTECTER LES VISAGES
        CvSeq* faces = cvHaarDetectObjects(
            gray,           // Image en gris
            cascade,        // Classifieur
            storage,        // Stockage
            1.1,            // Facteur d'échelle
            3,              // Nombre minimum de voisins
            0,              // Flags
            cvSize(30, 30)  // Taille minimum
        );
        
        // DESSINER LES RECTANGLES
        int face_count = 0;
        for (int i = 0; i < faces->total; i++) {
            CvRect* r = (CvRect*)cvGetSeqElem(faces, i);
            
            // Dessiner le rectangle
            cvRectangle(
                frame,
                cvPoint(r->x, r->y),
                cvPoint(r->x + r->width, r->y + r->height),
                colors[color_index % num_colors],
                2
            );
            
            // Afficher un numéro
            char face_num[10];
            sprintf(face_num, "%d", i+1);
            
            CvFont font;
            cvInitFont(&font, CV_FONT_HERSHEY_SIMPLEX, 0.5, 0.5, 0, 1, 8);
            cvPutText(frame, face_num, cvPoint(r->x + 5, r->y - 5), 
                     &font, colors[(color_index + 1) % num_colors]);
            
            face_count++;
        }
        
        face_count_total += face_count;
        
        // AFFICHER LES STATISTIQUES SUR L'IMAGE
        char stats[50];
        sprintf(stats, "Visages: %d", face_count);
        
        CvFont font_large;
        cvInitFont(&font_large, CV_FONT_HERSHEY_DUPLEX, 0.8, 0.8, 0, 2, 8);
        cvPutText(frame, stats, cvPoint(10, 30), &font_large, CV_RGB(0, 255, 255));
        
        // Afficher les instructions
        CvFont font_small;
        cvInitFont(&font_small, CV_FONT_HERSHEY_SIMPLEX, 0.5, 0.5, 0, 1, 8);
        cvPutText(frame, "ESC=Quitter  S=Sauver  C=Couleur", 
                 cvPoint(10, frame->height - 10), &font_small, CV_RGB(150, 150, 255));
        
        // Afficher le compteur de frames
        char frame_info[30];
        sprintf(frame_info, "Frame: %d", frame_count);
        cvPutText(frame, frame_info, cvPoint(frame->width - 100, 30), 
                 &font_small, CV_RGB(200, 200, 200));
        
        // Afficher l'image
        cvShowImage("Detection Visage C", frame);
        
        // Libérer l'image en gris
        cvReleaseImage(&gray);
        
        // VIDER LE STOCKAGE pour la prochaine détection
        cvClearMemStorage(storage);
        
        // GESTION DES TOUCHES
        int key = cvWaitKey(10);
        
        if (key == 27) {  // ESC
            printf("\nArrêt demandé par l'utilisateur\n");
            break;
        }
        else if (key == 's' || key == 'S') {
            // Sauvegarder la photo
            char filename[50];
            sprintf(filename, "detection_c_%d.jpg", photo_saved);
            
            if (cvSaveImage(filename, frame, 0)) {
                printf("Photo sauvegardée: %s (Visages: %d)\n", filename, face_count);
                photo_saved++;
            }
        }
        else if (key == 'c' || key == 'C') {
            // Changer la couleur
            color_index++;
            printf("Couleur changée: %d/%d\n", 
                   (color_index % num_colors) + 1, num_colors);
        }
        else if (key == 'i' || key == 'I') {
            // Statistiques
            printf("\n=== STATISTIQUES ===\n");
            printf("Frames traitées: %d\n", frame_count);
            printf("Visages détectés: %d\n", face_count_total);
            printf("Moyenne visages/frame: %.2f\n", 
                   (float)face_count_total / frame_count);
            printf("Photos sauvegardées: %d\n", photo_saved);
        }
    }
    
    // NETTOYAGE COMPLET (TRÈS IMPORTANT EN C !)
    printf("\nNettoyage des ressources...\n");
    
    // Libérer TOUT dans l'ordre inverse
    cvReleaseMemStorage(&storage);
    cvReleaseCapture(&capture);
    cvReleaseHaarClassifierCascade(&cascade);
    cvDestroyWindow("Detection Visage C");
    
    printf("\n========================================\n");
    printf("RAPPORT FINAL :\n");
    printf("  Frames traitées: %d\n", frame_count);
    printf("  Total visages détectés: %d\n", face_count_total);
    printf("  Photos sauvegardées: %d\n", photo_saved);
    printf("  Mémoire libérée avec succès\n");
    printf("========================================\n");
    
    return 0;
}