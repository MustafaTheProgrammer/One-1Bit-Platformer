#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

#define STATUS_ERROR 0

typedef struct{
    uint8_t *Memory;
    uint64_t Size;
    uint32_t Width;
    uint32_t Height;
    uint32_t Pitch;
} buffer;

struct tile{
    int x;
    int y;
    int type;
} tiles[50];

int coinx = -1;
int coiny = -1;
int coincollect = 0;
int coins = 0;

struct enemy{
    int x;
    int y;
    int xv;
    int yv;
    int timer;
    int type;
} enemies[3];

int playeridle[8][8] = {{0,0,0,1,1,0,0,0},
	                {0,0,0,1,1,0,0,0},
	                {0,1,1,1,1,1,1,0},
	                {1,0,1,1,1,1,0,1},
	                {1,0,1,1,1,1,0,1},
	                {0,0,1,1,1,1,0,0},
	                {0,0,1,0,0,1,0,0},
	                {0,0,1,0,0,1,0,0}};


int playerwalk[8][8] = {{0,0,0,1,1,0,0,0},
	                {0,0,0,1,1,0,0,0},
	                {0,1,1,1,1,1,1,0},
	                {1,0,1,1,1,1,0,1},
	                {0,0,1,1,1,1,0,0},
	                {0,0,1,1,1,1,0,0},
	                {0,1,0,0,0,0,1,0},
	                {1,0,0,0,0,0,0,1}};


int playerlose[8][8] = {{0,1,0,1,1,0,1,0},
	                {0,1,0,1,1,0,1,0},
	                {0,1,1,1,1,1,1,0},
	                {0,0,1,1,1,1,0,0},
	                {0,0,1,1,1,1,0,0},
	                {0,0,1,1,1,1,0,0},
	                {0,1,0,0,0,0,1,0},
	                {1,0,0,0,0,0,0,1}};

int walk1[5][11] = {{0,0,1,0,1,0,1,0,1,0,0},
                    {0,0,1,1,1,1,1,1,1,0,1},
                    {0,1,1,1,1,1,1,1,1,1,0},
                    {1,0,1,1,1,1,1,1,1,0,0},
                    {0,1,0,0,0,0,0,0,0,1,0}};

int walk2[5][11] = {{0,0,1,0,1,0,1,0,1,0,0},
                    {1,0,1,1,1,1,1,1,1,0,0},
                    {0,1,1,1,1,1,1,1,1,1,0},
                    {0,0,1,1,1,1,1,1,1,0,1},
                    {0,0,1,0,0,0,0,0,1,0,0}};

int jump1[8][11] = {{0,0,1,0,1,0,1,0,1,0,0},
                    {0,0,1,1,1,1,1,1,1,0,0},
                    {0,0,1,1,1,1,1,1,1,0,0},
                    {0,1,1,1,1,1,1,1,1,1,0},
                    {1,0,1,1,1,1,1,1,1,0,1},
                    {0,0,1,1,1,1,1,1,1,0,0},
                    {0,0,1,0,0,0,0,0,1,0,0},
                    {0,0,1,0,0,0,0,0,1,0,0}};

int jump2[8][11] = {{0,0,1,0,1,0,1,0,1,0,0},
                    {0,0,1,1,1,1,1,1,1,0,0},
                    {1,0,1,1,1,1,1,1,1,0,1},
                    {0,1,1,1,1,1,1,1,1,1,0},
                    {0,0,1,1,1,1,1,1,1,0,0},
                    {0,0,1,1,1,1,1,1,1,0,0},
                    {0,1,0,0,0,0,0,0,0,1,0},
                    {1,0,0,0,0,0,0,0,0,0,1}};

int house[18][14] = {{0,0,0,0,0,0,1,1,0,0,0,0,0,0},
                     {0,0,0,0,1,1,1,1,1,1,0,0,0,0},
                     {0,0,1,1,1,1,1,1,1,1,1,1,0,0},
                     {1,1,1,1,1,1,1,1,1,1,1,1,1,1},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0},
                     {0,1,1,1,1,1,1,1,1,1,1,1,1,0}};

int coin[4][4] = {{0,1,1,0},
                  {1,1,1,1},
                  {1,1,1,1},
                  {0,1,1,0}};

int spike[4][4] = {{0,0,1,0},
                   {0,1,1,0},
                   {0,1,1,1},
                   {1,1,1,1}};


int zero[4][4] = {{0,1,1,0},
                  {1,0,0,1},
                  {1,0,0,1},
		  {0,1,1,0}};

int one[4][4] = {{0,0,1,0},
                 {0,1,1,0},
                 {0,0,1,0},
                 {0,0,1,0}};

int two[4][4] = {{1,1,1,0},
                 {0,0,1,1},
                 {0,1,1,0},
                 {1,1,1,1}};

int three[4][4] = {{1,1,1,1},
                   {0,0,0,1},
                   {1,1,1,1},
                   {1,1,1,1}};

int four[4][4] = {{1,0,0,1},
                  {1,1,1,1},
                  {0,0,0,1},
                  {0,0,0,1}};

int slash[4][4] = {{0,0,1,0},
                   {0,0,1,0},
                   {0,1,0,0},
		   {0,1,0,0}};

int starttext[4][45] = {{1,1,1,1,0,1,1,1,1,0,1,1,1,1,0,0,1,1,0,0,1,1,0,0,0,1,1,1,1,0,0,0,1,0,0,1,0,1,1,1,1,0,1,0,1},
                        {1,1,1,1,0,1,1,1,1,0,1,1,1,1,0,1,0,0,0,1,0,0,0,0,0,1,1,1,1,0,0,0,1,1,1,0,0,1,1,1,1,0,1,0,1},
                        {1,0,0,0,0,1,0,1,0,0,1,0,0,0,0,0,1,1,0,0,1,1,0,0,0,1,0,1,0,0,0,0,1,0,1,0,0,1,0,0,0,0,0,1,0},
                        {1,0,0,0,0,1,0,0,1,0,1,1,1,1,0,1,1,0,0,1,1,0,0,0,0,1,0,0,1,0,0,0,1,0,0,1,0,1,1,1,1,0,0,1,0}};

int endtext[4][14] = {{1,1,1,1,0,1,1,0,1,0,1,1,1,0},
                      {1,1,1,1,0,1,1,0,1,0,1,0,0,1},
                      {1,0,0,0,0,1,0,1,1,0,1,0,0,1},
                      {1,1,1,1,0,1,0,1,1,0,1,1,1,0}};

int level1[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};


int level2[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0},
             	      {1,1,0,0,0,0,0,0,0,1,1,1,1,1,1,1},
             	      {1,1,1,0,0,0,6,0,0,1,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};

int level3[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,5,0,0,0,0,0,5,5,0,0,0,0,0},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};


int level4[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,1,5,1,5,1,5,1,0,0,0,0,0,0},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};

int level5[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,5,0,0,5,0,0,6,0},
             	      {0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {1,1,1,1,1,1,1,1,1,5,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};


int level6[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,2,0,0,0,0,3,0,0,0,0},
             	      {0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};

int level7[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,3,0,0},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};


int level8[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {1,1,1,1,1,1,0,0,3,0,0,0,3,0,0,0},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};

int level9[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	      {0,0,0,0,0,5,0,0,0,0,5,0,3,0,0,0},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	      {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};


int level10[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,4,0,0,1,1,1,1,1,1},
             	       {0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};

int level11[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,4,0,0,6,0,0,4,0},
             	       {0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1},
             	       {1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {1,1,1,1,1,1,0,0,0,4,0,0,0,1,1,1},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};


int level12[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0},
             	       {0,0,0,2,0,0,0,3,0,0,1,1,1,1,1,1},
             	       {0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};

int level13[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0},
             	       {0,0,1,5,5,1,5,5,1,5,5,0,0,0,0,0},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};


int level14[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,5,0,0,4,0,0,0,5,0,0,0,5,0},
             	       {0,0,1,1,1,1,1,0,0,1,1,1,1,1,1,1},
             	       {0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0},
             	       {1,1,1,1,1,1,1,5,0,0,0,0,6,0,0,0},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};

int level15[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	       {0,0,0,5,0,0,0,4,0,0,0,5,3,0,0,0},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	       {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};


int endlevel[12][16] = {{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
              	        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
             	        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
             	        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}};

void addtile(int x, int y, int type){
    for (int i = 0; i < 50; i++){
        if (tiles[i].x == -1){
	    tiles[i].x = x;
	    tiles[i].y = y;
	    tiles[i].type = type;
	    break;
	}
    }
}

void deletetiles(){
    for (int i = 0; i < 50; i++){
	tiles[i].x = -1;
    }
}


void addenemy(int x, int y, int type){
    for (int i = 0; i < 3; i++){
        if (enemies[i].x == -1){
	    enemies[i].x = x;
	    enemies[i].y = y;
	    enemies[i].xv = 6;
	    enemies[i].yv = 0;
	    enemies[i].timer = 0;
	    enemies[i].type = type;
	    break;
	}
    }
}

void deleteenemies(){
    for (int i = 0; i < 3; i++)
	enemies[i].x = -1;
}

void setpixel(buffer *Buffer, int32_t x, int32_t y, uint32_t color){
    if (x >= 0 && x <= 799 && y >= 0 && y <= 599){
        uint32_t *pixel = (uint32_t *)((uint32_t *)Buffer->Memory + ((Buffer->Height-1) - y) * Buffer->Width + x);
        *pixel = color;
    }
}

void rect(buffer *Buffer, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t color){
    for (int i = x; i < x + w; i++){
        for (int j = y; j < y + h; j++){
	    setpixel(Buffer, i, j, color);
	}
    }
}

void blit(buffer *Buffer, int w, int h, int sprite[h][w], int32_t x, int32_t y, int hflip, int vflip, int scale){
    for (int i = y; i < y+h; i++){
        for (int j = x; j < x+w; j++){
	    if (hflip == 0 && vflip == 0){
	    	switch (sprite[i-y][abs(j-(x+(h-1)))]){
			case 1: rect(Buffer, x + (scale * (j-x)), y + (scale * (i-y)), scale, scale,  0x000000);
			break;
	    	}
	    }
	    else if (hflip == 1 && vflip == 0){
	    	switch (sprite[i-y][j-x]){
			case 1: rect(Buffer, x + (scale * (j-x)), y + (scale * (i-y)), scale, scale,  0x000000);
			break;
	    	}
	    }
	    else if (hflip == 0 && vflip == 1){
	    	switch (sprite[abs(i-(y+(h-1)))][abs(j-(x+(w-1)))]){
			case 1: rect(Buffer, x + (scale * (j-x)), y + (scale * (i-y)), scale, scale,  0x000000);
			break;
	    	}
	    }
	    else if (hflip == 1 && vflip == 1){
	    	switch (sprite[abs(i-(y+(h-1)))][j-x]){
			case 1: rect(Buffer, x + (scale * (j-x)), y + (scale * (i-y)), scale, scale,  0x000000);
			break;
	    	}
	    }
	}
    }
}

void createlevel(int level[12][16]){
    for (int i = 0; i < 12; i++){
        for (int j = 0; j < 16; j++){
	    if (level[i][j] == 1)
	        addtile(j*50, 550-(i*50), 0);
	    else if (level[i][j] == 2)
	        addtile(j*50, 550-(i*50), 1);
	    else if (level[i][j] == 3)
	        addenemy(j*50 + 13, 550-(i*50), 0);
	    else if (level[i][j] == 4)
	        addenemy(j*50 + 13, 550-(i*50), 1);
	    else if (level[i][j] == 5)
	        addenemy(j*50 + 13, 550-(i*50), 2);
	    else if (level[i][j] == 6){
	        coinx = j*50 + 13; coiny = 550-(i*50); coincollect = 0;
	    }
	}
    }
}

int aabb(int minx1, int miny1, int maxx1, int maxy1, int minx2, int miny2, int maxx2, int maxy2){
    return minx1<=maxx2 && maxx1>=minx2 && miny1<=maxy2 && maxy1>=miny2;
}

int main(){
    Display *display = XOpenDisplay(0);
    Window rootwindow = XDefaultRootWindow(display);

    int screen = DefaultScreen(display);
    GC context = XDefaultGC(display, screen);

    int screendepth = 24;
    XVisualInfo visualinfo = {};
    if (STATUS_ERROR == XMatchVisualInfo(display, screen, screendepth, TrueColor, &visualinfo))
        printf("Error: no matching visual info\n");

    int windowx = 0;
    int windowy = 0;
    int windoww = 800;
    int windowh = 600;
    int borderw = 0;
    int windowdepth = visualinfo.depth;
    int windowclass = InputOutput;
    Visual* windowvisual = visualinfo.visual;

    int attributevaluemask = CWBackPixel | CWEventMask;
    XSetWindowAttributes windowattributes = {};
    windowattributes.background_pixel = 0xffffccaa;
    windowattributes.event_mask = StructureNotifyMask | KeyPressMask | KeyReleaseMask | ExposureMask;

    Window mainwindow = XCreateWindow(display, rootwindow, windowx, windowy, windoww, windowh, borderw, windowdepth, windowclass, windowvisual, attributevaluemask, &windowattributes);
    XMapWindow(display, mainwindow);
    XStoreName(display, mainwindow, "something...");

    Atom WM_DELETE_WINDOW = XInternAtom(display, "WM_DELETE_WINDOW", False);
    if (!XSetWMProtocols(display, mainwindow, &WM_DELETE_WINDOW, 1))
        printf("Couldn't register WM_DELETE_WINDOW property\n");

    int bitsperpixel = 32;
    int bytesperpixel = 4;
    int windowbuffersize = windoww * windowh * bytesperpixel;

    buffer Buffer = {};
    Buffer.Width = windoww;
    Buffer.Height = windowh;
    Buffer.Pitch = Buffer.Width * bytesperpixel;
    Buffer.Size = Buffer.Pitch * Buffer.Height;
    Buffer.Memory = (uint8_t *)malloc(Buffer.Size);

    int offset = 0;
    int bytesbetweenscanlines = 0;
    XImage *windowbuffer = XCreateImage(display, visualinfo.visual, visualinfo.depth, ZPixmap, offset, (char *)Buffer.Memory, windoww, windowh, bitsperpixel, bytesbetweenscanlines);

    int rkey = 0;
    int lkey = 0;
    int ukey = 0;

    int gamestate = 0;//0 is title, 1 is game
    
    struct player{
        int x;
	int y;
	int yv;
	int fall;
	int timer;
	int lose;
    };

    struct player p = {};
    p.x = 0;
    p.y = 200;

    int level = 1;
    int win = 0;
    
    deletetiles();
    deleteenemies();

    int running = 1;
    while (running){
	while (XPending(display) > 0){
	    XEvent generalevent = {};
	    XNextEvent(display, &generalevent);
	    switch (generalevent.type){
		case KeyPress:
		{
		    XKeyPressedEvent *event = (XKeyPressedEvent *)&generalevent;
	            if (event->keycode == XKeysymToKeycode(display, XK_Right))
			rkey = 1;
	            if (event->keycode == XKeysymToKeycode(display, XK_Left))
			lkey = 1;
	            if (event->keycode == XKeysymToKeycode(display, XK_Up))
			ukey = 1;
		} break;
		case KeyRelease:
		{
		    XKeyPressedEvent *event = (XKeyPressedEvent *)&generalevent;
	            if (event->keycode == XKeysymToKeycode(display, XK_Right))
			rkey = 0;
	            if (event->keycode == XKeysymToKeycode(display, XK_Left))
			lkey = 0;
	            if (event->keycode == XKeysymToKeycode(display, XK_Up))
			ukey = 0;
		} break;
		case ClientMessage:
		{
		    XClientMessageEvent *event = (XClientMessageEvent *)&generalevent;
		    if ((Atom)event->data.l[0] == WM_DELETE_WINDOW){
		        XDestroyWindow(display, mainwindow);
			running = 0;
		    }
		} break;
		    
		case ConfigureNotify:
	        {
		    XConfigureEvent *event = (XConfigureEvent *)&generalevent;
		    windoww = event->width;
		    windowh = event->height;

		    XDestroyImage(windowbuffer);

                    Buffer.Width = windoww;
                    Buffer.Height = windowh;
                    Buffer.Pitch = Buffer.Width * bytesperpixel;
                    Buffer.Size = Buffer.Pitch * Buffer.Height;
                    Buffer.Memory = (uint8_t *)malloc(Buffer.Size);
                
                    windowbuffer = XCreateImage(display, visualinfo.visual, visualinfo.depth, ZPixmap, offset, (char *)Buffer.Memory, windoww, windowh, bitsperpixel, bytesbetweenscanlines);
		 } break;
	    }
	}
	rect(&Buffer, 0, 0, 800, 600, 0x7f7f7f);
	//update
	if (gamestate == 0){
            if (rkey == 1){
	        createlevel(level1);
		gamestate = 1;
	    }
	    blit(&Buffer, 45, 4, starttext, 0, 0, 1, 1, 8);
	}
	else if (gamestate == 1){
	    //update
	    if (win == 0){
	        if (p.lose == 0){
	            if (rkey){
		        p.timer++;
		        if (p.timer == 5)
			    p.timer = 0;
		        p.x += 8;
		    }
	            if (lkey){
		        p.timer++;
		        if (p.timer == 5)
		            p.timer = 0;
	                p.x -= 8;
	                if (p.x < 0)
	                    p.x = 0;
		    }

                    if (rkey == 0 && lkey == 0)
	                p.timer = 0;

	            for (int i = 0; i < 50; i++){
	                if (aabb(p.x, p.y, p.x + 24, p.y + 49, tiles[i].x, tiles[i].y, tiles[i].x + 49, tiles[i].y + 49) && tiles[i].type == 0){
		            if (rkey)
		                p.x = tiles[i].x - 25;
		            if (lkey)
		     	        p.x = tiles[i].x + 50;
		        }
	            }
	   
                    p.yv -= 2;
	            p.y += p.yv;
	            p.fall++;
            
	            for (int i = 0; i < 50; i++){
	                if (aabb(p.x, p.y, p.x + 24, p.y + 49, tiles[i].x, tiles[i].y, tiles[i].x + 49, tiles[i].y + 49) && tiles[i].type == 0){
                            if (p.yv > 0){
		                p.y = tiles[i].y - 50;
			        p.yv = 0;
		            }
		            else{
		                p.y = tiles[i].y + 50;
			        p.yv = 0;
			        p.fall = 0;
		            }
		        }
	            }

	            if (ukey == 1 && p.fall == 0)
		        p.yv = 22;

		    if (p.x + 24 > 799){
		        p.x = 0;
		        deletetiles();
		        deleteenemies();
		        level++;
		        switch (level){
		            case 2: createlevel(level2);
			    break;
		            case 3: createlevel(level3);
			    break;
		            case 4: createlevel(level4);
			    break;
		            case 5: createlevel(level5);
			    break;
		            case 6: createlevel(level6);
			    break;
		            case 7: createlevel(level7);
			    break;
		            case 8: createlevel(level8);
			    break;
		            case 9: createlevel(level9);
			    break;
		            case 10: createlevel(level10);
			    break;
		            case 11: createlevel(level11);
			    break;
		            case 12: createlevel(level12);
			    break;
		            case 13: createlevel(level13);
			    break;
		            case 14: createlevel(level14);
			    break;
		            case 15: createlevel(level15);
			    break;
		            case 16: createlevel(endlevel);
			    break;
		        }
		    }

		    if (p.x > 400 && level == 16)
			win = 1;
	        }
	        else{
	            if (p.y >= 0){
	                p.yv -= 2;
		        p.y += p.yv;
		    }
		    else{
		        p.lose++;
		        if (p.lose == 15){
		            deletetiles();
			    deleteenemies();
			    createlevel(level1);
			    p.x = 0;
			    p.y = 100;
			    p.yv = 0;
			    p.lose = 0;
			    level = 1;
			    coins = 0;
			    coincollect = 0;
			    coinx = -1;
			    coiny = -1;
		        }
		    }
	        }
	    }
	    else{
	        if (p.timer != 70)
		    p.timer++;
		if (p.timer < 30){
		    p.yv -= 2;
		    p.y += p.yv;
		    if (p.y < 150){
		        p.y = 150;
			p.yv = 0;
		    }
		}
		else{
		    if (p.timer < 45){
		        p.x += 8;
		    }
		}
	    }

	    if (coinx != -1){
	        if (aabb(p.x, p.y, p.x + 24, p.y + 49, coinx, coiny, coinx + 25, coiny + 25) && coincollect == 0){
		    coincollect = 1;
		    coins++;
		}
	    }

	    for (int i = 0; i < 3; i++){
	        if (enemies[i].x != -1){
		    if (enemies[i].type == 0){
		        enemies[i].x += enemies[i].xv;
			for (int j = 0; j < 50; j++){
			    if (aabb(enemies[i].x, enemies[i].y, enemies[i].x + 24, enemies[i].y + 49, tiles[j].x, tiles[j].y, tiles[j].x + 49, tiles[j].y + 49))
			        enemies[i].xv *= -1;
			}
			if (enemies[i].x <= 0 || enemies[i].x + 24 >= 799)
			    enemies[i].xv *= -1;
                        enemies[i].timer++;
			if (enemies[i].timer == 5)
		            enemies[i].timer = 0;
		    }
		    if (enemies[i].type == 1){
		        enemies[i].timer++;
		        if (enemies[i].timer == 20)
			    enemies[i].yv = 22;
		        if (enemies[i].timer > 20){
		            enemies[i].yv -= 2;
			    enemies[i].y += enemies[i].yv;
		            if (enemies[i].yv == -20)
			        enemies[i].timer = 0;
		        }
		    }

		    if (aabb(p.x, p.y, p.x + 24, p.y + 49, enemies[i].x, enemies[i].y, enemies[i].x + 24, enemies[i].y + (24+(25*(enemies[i].type != 2)))) && p.lose == 0){
		        p.lose = 1;
			p.yv = 14;
		    }
		}
		else
		    break;
	    }

	    //render
	    for (int i = 0; i < 50; i++){
	        if (tiles[i].x != -1){
		    if (tiles[i].type == 0)
		        rect(&Buffer, tiles[i].x, tiles[i].y, 50, 50, 0x000000);
		}
		else
	            break;
	    }

	    if (coinx != -1 && coincollect == 0)
		blit(&Buffer, 4, 4, coin, coinx, coiny, 0, 0, 8);

	    for (int i = 0; i < 3; i++){
	        if (enemies[i].x != -1){
		    if (enemies[i].type == 0){
		        if (enemies[i].timer < 3)
			    blit(&Buffer, 11, 5, walk1, enemies[i].x-15, enemies[i].y, 0, 1, 8);
			else
			    blit(&Buffer, 11, 5, walk2, enemies[i].x-15, enemies[i].y, 0, 1, 8);
		    }
		    else if (enemies[i].type == 1){
		        if (enemies[i].timer <= 20)
			    blit(&Buffer, 11, 8, jump1, enemies[i].x-16, enemies[i].y, 0, 1, 8);
		        else 
			    blit(&Buffer, 11, 8, jump2, enemies[i].x-16, enemies[i].y, 0, 1, 8);
		    }
		    else if (enemies[i].type == 2)
			blit(&Buffer, 4, 4, spike, enemies[i].x, enemies[i].y, 0, 1, 8);
		}
		else
		    break;
	    }

            if (win == 0){
	        if (p.y >= 0){
	            if (p.lose == 0){
		        if (p.fall > 0)
			    blit(&Buffer, 8, 8, playerwalk, p.x - 13, p.y, 0, 1, 8);
		        else
			    if (p.timer > 0 && p.timer <= 2)
			        blit(&Buffer, 8, 8, playerwalk, p.x - 13, p.y, 0, 1, 8);
		            else
		      	        blit(&Buffer, 8, 8, playeridle, p.x - 13, p.y, 0, 1, 8);
		    }
		    else
		        blit(&Buffer, 8, 8, playerlose, p.x - 13, p.y, 0, 1, 8);
	        }
	    }
	    else{
	        if (p.timer <= 30){
		    if (p.y > 150)
		        blit(&Buffer, 8, 8, playerwalk, p.x - 13, p.y, 0, 1, 8);
		    else
		      	blit(&Buffer, 8, 8, playeridle, p.x - 13, p.y, 0, 1, 8);

		}
		else{
		    if (p.timer == 31 || p.timer == 32 || p.timer == 35 || p.timer == 36 || p.timer == 39 || p.timer == 40 || p.timer == 43 || p.timer == 44)
		        blit(&Buffer, 8, 8, playerwalk, p.x - 13, p.y, 0, 1, 8);
		    else
		      	blit(&Buffer, 8, 8, playeridle, p.x - 13, p.y, 0, 1, 8);
		}
	    }

	    blit(&Buffer, 4, 4, coin, 10, 560, 0, 0, 8);
	    blit(&Buffer, 4, 4, slash, 112, 560, 0, 0, 8);
	    blit(&Buffer, 4, 4, four, 150, 560, 1, 1, 8);
	    switch (coins){
	        case 0: blit(&Buffer, 4, 4, zero, 74, 560, 0, 1, 8);
		break;
	        case 1: blit(&Buffer, 4, 4, one, 74, 560, 1, 1, 8);
		break;
	        case 2: blit(&Buffer, 4, 4, two, 74, 560, 1, 1, 8);
		break;
	        case 3: blit(&Buffer, 4, 4, three, 74, 560, 1, 1, 8);
		break;
	        case 4: blit(&Buffer, 4, 4, four, 74, 560, 1, 1, 8);
		break;
	    }

	    if (level == 16){
		blit(&Buffer, 14, 18, house, 500, 150, 0, 1, 8);
		if (p.timer == 70)
	            blit(&Buffer, 14, 4, endtext, 200, 200, 1, 1, 8);
	    }
	        
	}

	int sourcex = 0;
	int sourcey = 0;
	int destx = 0;
	int desty = 0;
	XPutImage(display, mainwindow, context, windowbuffer, sourcex, sourcey, destx, desty, windoww, windowh);
	usleep(25 * 1000);
    }
}
