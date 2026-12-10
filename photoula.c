#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int pix_eof(int a) /*ελεγχοσ EOF */
{
    if(a==EOF)
    {
        fprintf(stderr ,"Input error!\n");
        return 1;
    }
    return 0;
}

int euresh_platous_uyous(void) /* ευρεση πλατουσ υψους */
{
    int k=0, a;
    while(( (a=getchar() )=='\n'||a==' '|| a=='\r' ||a=='\t'||a=='#'))
    {
        if(a!=EOF)
        {
            if(a=='#')
            {
                do
                {
                    a=getchar();
                } while (a!='\n' && a!=EOF);
            }
        }
        else
        {
            fprintf(stderr,"Input error!\n");
            return 1;
        }
    }
    if(a>='0' && a<='9')
    {
       while(a>='0' && a<='9')
        {
            k = k * 10 + (a - '0');
            a=getchar();
        }  
    } else
    {
        fprintf(stderr,"Input error!\n");
        return 1;
    }
   
    return k;
}

int max_xrwma(void) /* ευρεση του max ,δηλαδή του μεγιστου δυνατού χρώματοσ πίξελ*/
{
    int max = euresh_platous_uyous();
    return max;
}

int ppm_to_pgm_to_pbm(int num1, int T) /* μετατροπή απο έγχρωμο ασπρόμαυρο*/
{
    if(num1 != '3' && num1 != '6')
    {
        fprintf(stderr, "Unsupported conversion\n");
        return 1;
    }

    int platos= euresh_platous_uyous();
    int uyos= euresh_platous_uyous();
    int max=max_xrwma();

    if(T == -1)
    {
        T =(max+1)/2;
    }
    else if(T > max)
    {
        fprintf(stderr, "Input error!\n");
        return 1;
    }

    int i, j;
    int k=0;
    int g_pixel=0;
    int RGB[3];

    if(platos <= 0 || uyos <= 0 || max <= 0)
    {
        fprintf(stderr, "Input error!\n");
        return 1;
    }

    if(num1=='3')
    {
        printf("P1\n");
        printf("%d %d\n", platos, uyos);

        int pix=getchar();
        for (i=0 ;i<platos * uyos ; i++)
        {
            for(j=0; j<3; j++)
            {
                while(pix == ' ' || pix == '\n' || pix == '\t' || pix == '\r')
                {
                    pix=getchar();
                    if(pix_eof(pix)==1)
                    {
                        return 1;
                    }
                }

                k=0;
                while(pix >= '0' && pix <= '9')
                {
                    k=k * 10 + (pix - '0');
                    pix=getchar();
                }

                if(k>max)
                {
                    fprintf(stderr, "Input error!\n");
                    return 1;
                }

                RGB[j]=k;
            }

            g_pixel=(299 * RGB[0] + 587 * RGB[1] + 114 * RGB[2]) / 1000;

            if (g_pixel > T)
            {
                printf("0 ");
            }
            else
            {
                printf("1 ");
            }

            if (((i + 1) % platos) == 0)
            {
                printf("\n");
            }
        }
    }
    else if(num1=='6')
    {
        printf("P4\n");
        printf("%d %d\n", platos, uyos);

        int pix;
        int r, c;
        for(r=0 ;r<uyos ; r++)
        {
            unsigned char byte=0;
            int bits=0;
            for(c=0 ;c<platos ; c++)
            {
                for(j=0 ;j<3 ; j++)
                {
                    pix=getchar();
                    if(pix == EOF || pix > max)
                    {
                        fprintf(stderr, "Input error!\n");
                        return 1;
                    }
                    RGB[j]=pix;
                }

                g_pixel=(299 * RGB[0] + 587 * RGB[1] + 114 * RGB[2])/1000;

                int bit;
                if(g_pixel > T)
                {
                    bit=0;
                }
                else
                {
                    bit=1;
                }

                byte=(byte << 1) | bit;
                bits++;
                if(bits==8)
                {
                    putchar(byte);
                    byte=0;
                    bits=0;
                }
            }
            if(bits>0)
            {
                int leipoun=8-bits;
                byte=(byte << leipoun) | ((1 << leipoun) - 1);
                putchar(byte);
            }
        }
    }

    return 0;
}

int sun_pgm(int num1) /* μεατροπέσ σε γκρίζα μορφή*/
{
    if(num1=='1'||num1=='4')
    {
        fprintf(stderr,"Unsupported conversion\n");
        return 1;
    }
    int platos=euresh_platous_uyous();
    int uyos=euresh_platous_uyous();
    int max=max_xrwma();

    int i,j;
    int k=0, b;
    int RGB[3];

    if (num1=='2')
    {
        printf("P2\n");
        printf("%d %d\n", platos, uyos);
        printf("%d\n", max);

        int a;
        while ((a=getchar()) !=EOF)
        {
            if(a<=max)
            {
                putchar(a);
            }else
            {
                fprintf(stderr ,"Input error!\n");
                return 1;
            }
            
        }
    }
    else if(num1=='5')
    {
        printf("P5\n");
        printf("%d %d\n", platos, uyos);
        printf("%d\n", max);
        int a;
        while ((a=getchar()) !=EOF)
        {
            if(a<=max)
            {
                putchar(a);
            }else
            {
                fprintf(stderr ,"Input error!\n");
                return 1;
            }
            
        }
    }
    else if(num1=='3')
    {
        printf("P2\n");
        printf("%d %d\n",platos,uyos);
        printf("%d\n",max);

        int pix=getchar();
        for(i=0; i<platos*uyos; i++)
        {
            for(j=0; j<3; j++)
            {
                while (pix == ' '|| pix == '\n'|| pix == '\t' || pix == '\r')
                {
                    pix = getchar();
                    pix_eof(pix);
                }
                k=0;
                while(pix>='0'&& pix<='9')
                {
                    k=k*10+( pix-'0');
                    pix=getchar();
                }
                if(k<=max)
                {
                    RGB[j]=k;
                }
                else
                {
                    fprintf(stderr ,"Input error!\n");
                    return 1;
                }
            }
            b=((299*RGB[0]+587*RGB[1]+114*RGB[2]) / 1000);
            if(b<=max)
            {
                printf("%d", b);
            }else
            {
                fprintf(stderr ,"Input error!\n");
                return 1;
            }

            if( ( (i+1)%platos)==0 )
            {
                printf("\n");
            }
        }
    }
    else if(num1=='6')
    {
        int pix;

        printf("P5\n");
        printf("%d %d\n",platos,uyos);
        printf("%d\n",max);

        for(i=0; i<platos*uyos; i++)
        {
            for(j=0; j<3; j++)
            {
                pix=getchar();
                if(pix==EOF)
                {
                    fprintf(stderr ,"Input error!\n");
                    return 1;
                }
                RGB[j]=pix;
            }
            if( ( (299*RGB[0]+587*RGB[1]+114*RGB[2])/1000)<=max )
            {
                putchar((299*RGB[0]+587*RGB[1]+114*RGB[2])/1000);
            }else
            {
                fprintf(stderr ,"Input error!\n");
                return 1;  
            }
        }
    }
    return 0;
}

int sun_ppm(int num1) /* μετατροπς σε έγχρωμη μορφη*/
{
    if(num1=='1'|| num1=='2'|| num1=='4'|| num1=='5')
    {
        fprintf(stderr ,"Unsupported conversion\n");
        return 1;
    }

    int platos=euresh_platous_uyous();
    int uyos=euresh_platous_uyous();
    int max=max_xrwma();

    if(num1=='3')
    {
        printf("P3\n");
        printf("%d %d\n", platos, uyos);
        printf("%d\n", max);

        int a;
        while( (a=getchar() ) !=EOF )
        {
            if(a<=max)
            {
                putchar(a);
            }else
            {
                fprintf(stderr ,"Input error!\n");
                return 1;
            }
        }
    }
    else if(num1=='6')
    {
        printf("P6\n");
        printf("%d %d\n", platos, uyos);
        printf("%d\n", max);
        int a;
        while ((a=getchar()) !=EOF)
        {
            if(a<=max)
            {
                putchar(a);
            }else
            {
                fprintf(stderr ,"Input error!\n");
                return 1;
            }
        }
    }
    return 0;
}

int sun_pbm1(int num1,char *thr) /* μετατροπη σε ασπορμαυρο με threshold απο χρήστη*/
{
    int T = atoi(thr);

if(num1=='6' || num1=='3')
    {
        if(ppm_to_pgm_to_pbm(num1,T)==1 )
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }

    int platos=euresh_platous_uyous();
    int uyos=euresh_platous_uyous();
    int i,k=0;


    if(num1=='1')
    {
        printf("P1\n");
        printf("%d %d\n", platos, uyos);

        int a;
        while ((a=getchar()) !=EOF )
        {
            printf("%c", a);
        }
        return 0;
    }
    else if(num1=='4')
    {
        printf("P4\n");
        printf("%d %d\n", platos, uyos);

        int a;
        while ((a=getchar()) !=EOF)
        {
            printf("%c", a);
        }
        return 0;
    }
    else if(num1=='2' || num1=='5')
    {
        int max=max_xrwma();
        if(T>max)
        {
           fprintf(stderr, "Input error!\n");
            return 1; 
        }

        if(num1=='2')
        {
            

            printf("P1\n");
            printf("%d %d\n", platos, uyos);

            int pix=getchar();
            for(i=0; i<platos*uyos; i++)
            {
                while(pix==' ' || pix=='\n' || pix=='\t' || pix=='\r')
                {
                    pix=getchar();
                }

                k=0;
                while(pix>='0' && pix<='9')
                {
                    k=k*10+(pix-'0');
                    pix=getchar();
                }

                if(k>T)
                {
                    printf("0 ");
                }
                else
                {
                    printf("1 ");
                }

                if(((i+1)%platos)==0)
                {
                    printf("\n");
                }
            }
        }
        else if(num1=='5')
        {
            printf("P4\n");
            printf("%d %d\n", platos, uyos);

            int pix;
            for(i=0; i<platos*uyos; i++)
            {
                pix=getchar();
                if(pix>T)
                {
                    printf("0");
                }
                else
                {
                    printf("1");
                }
            }
        }
        return 0;
    }
    fprintf(stderr, "Unsupported conversion\n");
    return 1;
}

int sun_pbm2(int num1) /* μεταροπή σε ασπρομαυρο χωρίς δοσμένο απο τον χρήστη threshold*/
{
    if(num1=='6' || num1=='3')
    {
        if(ppm_to_pgm_to_pbm(num1,-1)==1 )
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }

    int platos=euresh_platous_uyous();
    int uyos=euresh_platous_uyous();
    int max, T, i, k=0;

    if(num1=='1')
    {
        printf("P1\n");
        printf("%d %d\n", platos, uyos);

        int a;
        while ((a=getchar()) !=EOF )
        {
            printf("%c", a);
        }
        return 0;
    }
    else if(num1=='4')
    {
        printf("P4\n");
        printf("%d %d\n", platos, uyos);

        int a;
        while ((a=getchar()) !=EOF)
        {
            printf("%c", a);
        }
        return 0;
    }
    else if(num1=='2' || num1=='5') 
    {
        max=max_xrwma();
        T=(max+1)/2;

        if(num1=='2')
        {
            printf("P1\n");
            printf("%d %d\n", platos, uyos);

            int pix=getchar();
            for(i=0; i<platos*uyos; i++)
            {
                while(pix == ' '|| pix == '\n'|| pix == '\t' || pix == '\r')
                {
                    pix = getchar();
                    pix_eof(pix);
                }

                k=0;
                while(pix>='0'&& pix<='9')
                {
                    k=k*10+( pix-'0');
                    pix=getchar();
                }

                if(k>T)
                {
                    printf("0 ");
                }
                else
                {
                    printf("1 ");
                }

                if( ( (i+1)%platos)==0 )
                {
                    printf("\n");
                }
            }
        }
        else if(num1=='5')
        {
            printf("P4\n");
            printf("%d %d\n", platos, uyos);

            int pix;
            for(i=0; i<platos*uyos; i++)
            {
                pix=getchar();
                if(pix>T)
                {
                    printf("0");
                }
                else
                {
                    printf("1");
                }
            }
        }
        return 0;
    }

    fprintf(stderr, "Unsupported conversion\n");
    return 1;
}

int main(int argc, char * argv[]) 
{
    int i , z ;
    int flag=0, flag_to=0, flag_thr=0;

    for(i = 1; i < argc; i++)/*help check*/
    {
        if(strcmp(argv[i],"--help")==0) 
        {
            printf("Usage:. Το--help  .This programm transforms images to ppm,pgm or pbm\n");
            return 0;
        }

        if(strcmp(argv[i],"--to")==0) 
        {
            flag_to++ ;
        }
    }

    for(i = 1; i < argc; i++) /*threshold check*/

    {
        if(strcmp(argv[i],"--threshold")==0)
        {
            for(z = 1; z < argc; z++)
            {
                if(strcmp(argv[z],"pgm")==0 || strcmp(argv[z],"ppm")==0)
                {
                    fprintf(stderr ,"Usage: ./photoula --to <ppm|pgm|pbm> [options]\n"); 
                    return 1;
                }
            }
            flag_thr++ ;
        }
    }
    
    if(flag_to==0 || flag_to > 1 || flag_thr >1) /* check λάθος ορισμάτων*/
    {
       fprintf(stderr ,"Usage: ./photoula --to <ppm|pgm|pbm> [options]\n"); 
       return 1;
    }

    for(i = 1; i < argc; i++)// unknown argument
    {
        if(flag_thr==1)
        {
            if( (strcmp(argv[i],"--to")!=0)&& (strcmp(argv[i],"pgm")!=0)&& (strcmp(argv[i],"pbm")!=0)&& (strcmp(argv[i],"ppm")!=0)&& (*argv[i]>='0'&&*argv[i]<='9') !=0 )
            {
                fprintf(stderr ,"Usage: ./photoula --to <ppm|pgm|pbm> [options]\n"); 
                return 1;
            }
        }else
        {
             if( (strcmp(argv[i],"--to")!=0)&& (strcmp(argv[i],"pgm")!=0)&& (strcmp(argv[i],"pbm")!=0)&& (strcmp(argv[i],"ppm")!=0) )
            {
                fprintf(stderr ,"Usage: ./photoula --to <ppm|pgm|pbm> [options]\n"); 
                return 1;
            }

        }
    }

    
    
    for(i = 1; i < argc; i++)/* check ορισμα --to και τυπου μετατροπής*/
        {
            if(strcmp(argv[i],"--to")==0) 
            {   if(i + 1 < argc)
                {
                    if(strcmp(argv[i+1],"ppm")!=0 && strcmp(argv[i+1],"pgm")!=0 && strcmp(argv[i+1],"pbm")!=0 ) 
                    {
                        fprintf(stderr ,"Usage: ./photoula --to <ppm|pgm|pbm> [options]\n"); 
                        return 1; 
                    } 
                }else
                {
                    fprintf(stderr ,"Usage: ./photoula --to <ppm|pgm|pbm> [options]\n"); 
                    return 1;
                }
            } 
        }
    
    char *threshold_pointer=NULL;
    int magic_number=getchar(); /* διαβασμα μαγικου αριθμου(γραμμα P)*/
    int num1=getchar();    /* διαβασμα μαγικου αριθμου(αριθμοσ 1-6)*/

    if(magic_number != 'P' || num1<'1' || num1>'6' ) /* check μαγικου αριθμου */
    {
        fprintf(stderr, "Input error!\n");
        return 1;
    }


    if(flag_to==1) /* Αν δοθηκε --to τοτε κανε check για τυπο αρχειου*/
    {
        for(i = 1 ; i < argc ; i++)
        {
            if(strcmp(argv[i],"--to")==0)
            {
                if(i + 1 >= argc)
                {
                    fprintf(stderr, "Input error!\n");
                    return 1;
                }

                if(strcmp(argv[i+1],"pgm")==0)
                {
                    if(sun_pgm( num1)==1 )
                    {
                        return 1;
                    }
                }
                else if(strcmp(argv[i+1],"ppm")==0) 
                {
                    if(sun_ppm(num1)==1)
                    {
                        return 1;
                    }
                }
                else if(strcmp(argv[i+1],"pbm")==0)
                {
                    flag=1;
                    for(z = 1 ; z < argc ; z++)
                    {
                        if(strcmp(argv[z],"--threshold")==0)
                        {
                            if(z+1<argc && *argv[z+1]>'0')
                            {
                                threshold_pointer=argv[z+1];
                            }
                            else
                            {
                                fprintf(stderr, "Usage: ./photoula --to <ppm|pgm|pbm> [options]\n");
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }else
    {
        fprintf(stderr ,"Usage: ./photoula --to <ppm|pgm|pbm> [options]");
        return 1;
    }

    if(flag==1)
    {
        if(threshold_pointer!=NULL)
        {
            if(sun_pbm1(num1,threshold_pointer)==1)
            {
                return 1;
            }else
            {
                return 0;   
            }
        }
        else
        {
                if(sun_pbm2(num1)==1)
                {
                    return 1;
                }else
                {
                    return 0;
                }
            
        }
    }

    return 0;
}