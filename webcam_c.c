#include <opencv/cv.h>
#include <opencv/highgui.h>
#include <stdio.h>
#include <time.h>

int main() {
    printf("===================================\n");
    printf("WEBCAM EN C PUR - OpenCV C API\n");
    printf("===================================\n\n");
    
    // 1. OUVRIR LA CAMÉRA
    printf("[1/3] Ouverture de la webcam...\n");
    
    // cvCaptureFromCAM(0) = première caméra
    CvCapture* capture = cvCaptureFromCAM(0);
    
    if (!capture) {
        fprintf(stderr, "ERREUR: Impossible d'ouvrir la webcam!\n");
        fprintf(stderr, "Essaie cvCaptureFromCAM(1) ou (2)...\n");
        return -1;
    }
    
    printf("✓ Webcam ouverte avec succès\n");
    
    // 2. CONFIGURER LA RÉSOLUTION
    printf("[2/3] Configuration de la résolution...\n");
    cvSetCaptureProperty(capture, CV_CAP_PROP_FRAME_WIDTH, 640);
    cvSetCaptureProperty(capture, CV_CAP_PROP_FRAME_HEIGHT, 480);
    
    // 3. CRÉER LA FENÊTRE
    printf("[3/3] Création de la fenêtre...\n");
    cvNamedWindow("Webcam C Pur", CV_WINDOW_AUTOSIZE);
    cvResizeWindow("Webcam C Pur", 800, 600);
    
    printf("\n===================================\n");
    printf("INSTRUCTIONS :\n");
    printf("  ESC ou 'q' = Quitter\n");
    printf("  's' = Sauvegarder une photo\n");
    printf("  'i' = Infos techniques\n");
    printf("===================================\n\n");
    
    printf("Démarrage de l'affichage...\n");
    
    IplImage* frame = NULL;
    int frame_count = 0;
    int photo_count = 0;
    time_t start_time = time(NULL);
    
    // 4. BOUCLE PRINCIPALE
    while (1) {
        // Capturer une image
        frame = cvQueryFrame(capture);
        
        if (!frame) {
            fprintf(stderr, "ERREUR: Image vide!\n");
            break;
        }
        
        frame_count++;
        
        // Calculer les FPS toutes les 30 images
        if (frame_count % 30 == 0) {
            time_t current_time = time(NULL);
            double elapsed = difftime(current_time, start_time);
            double fps = 30.0 / elapsed;
            
            if (elapsed > 0) {
                printf("FPS: %.1f  Frames: %d\n", fps, frame_count);
            }
            start_time = current_time;
        }
        
        // Afficher l'image
        cvShowImage("Webcam C Pur", frame);
        
        // Gérer les touches
        char key = cvWaitKey(10);
        
        if (key == 27 || key == 'q' || key == 'Q') {  // ESC ou 'q'
            printf("\nArrêt demandé par l'utilisateur\n");
            break;
        }
        else if (key == 's' || key == 'S') {
            // Sauvegarder la photo
            char filename[50];
            sprintf(filename, "photo_c_%d.jpg", photo_count);
            
            if (cvSaveImage(filename, frame, 0)) {
                printf("Photo sauvegardée: %s\n", filename);
                photo_count++;
            } else {
                fprintf(stderr, "ERREUR: Impossible de sauvegarder %s\n", filename);
            }
        }
        else if (key == 'i' || key == 'I') {
            // Afficher les infos de l'image
            printf("\n=== INFOS IMAGE ===\n");
            printf("Largeur: %d pixels\n", frame->width);
            printf("Hauteur: %d pixels\n", frame->height);
            printf("Canaux: %d\n", frame->nChannels);
            printf("Profondeur: %d bits/canal\n", frame->depth);
            printf("Taille image: %d octets\n", frame->imageSize);
            printf("Lignes alignées: %d\n", frame->widthStep);
        }
    }
    
    // 5. NETTOYAGE (TRÈS IMPORTANT EN C !)
    printf("\nNettoyage des ressources...\n");
    
    // Fermer la capture
    cvReleaseCapture(&capture);
    
    // Détruire la fenêtre
    cvDestroyWindow("Webcam C Pur");
    
    printf("\n===================================\n");
    printf("STATISTIQUES FINALES :\n");
    printf("  Images affichées: %d\n", frame_count);
    printf("  Photos sauvegardées: %d\n", photo_count);
    printf("  Programme terminé avec succès\n");
    printf("===================================\n");
    
    return 0;
}