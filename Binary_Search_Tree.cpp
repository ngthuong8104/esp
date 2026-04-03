#include <stdio.h>
#include <conio.h>
#include <time.h>
#include <cstdlib>

FILE *fp, *fo;

typedef int ItemType;

struct TNode
{
	ItemType Info;
	TNode *Left;
	TNode *Right;
};

struct BTree
{
	TNode *root;
};

// Begin: Find x in tree
TNode *findTNode(TNode *root, ItemType x) // Find x by traverseNLR
{
	if (root == NULL)
		return NULL;
	if (root->Info == x)
		return root;
	if (root->Info > x)
		return findTNode(root->Left, x);
	if (root->Info < x)
		return findTNode(root->Right, x);
}
// End: Find x in tree

// Begin: create node
TNode *CreateTNode(ItemType x)
{
	TNode *p = new TNode;

	if (p == NULL)
		printf("\nbo nho ko du");

	p->Info = x;
	p->Left = NULL;
	p->Right = NULL;
	return p;
}
// End: create node

// Begin: Create Tree and do work with tree
void InitTree(BTree &BT)
{
	BT.root = NULL;
}

int InsertNodeLeft(TNode *root, ItemType x)
{
	TNode *p = CreateTNode(x); // tao node voi gia tri x;

	if (root == NULL)
		return 0; // ko co cay tra ve 0

	if (root->Left != NULL)
		return 0; // da ton tai root trai

	root->Left = p; // lien ket node trai
	return 1;
}

int InsertNodeRight(TNode *root, ItemType x)
{
	TNode *q = CreateTNode(x); // tao node voi gia tri x

	if (root == NULL) // ko ton tai cay
		return 0;

	if (root->Right != NULL) // da ton tai root phai
		return 0;

	root->Right = q; // lien ket Node phai
	return 1;
}

// Begin: Create tree NLR no Recursion
void AddTNode(TNode *&root, ItemType x) // add node to binary tree
{
	if (root == NULL)
	{
		root = CreateTNode(x); // create and add node to tree
	}
	else if (root->Info > x) // compare x and value of root
	{
		AddTNode(root->Left, x); // recursion into Left root
	}
	else if (root->Info < x) // compare x and value of root
	{
		AddTNode(root->Right, x); // recursion into Right root
	}
}

int insertTNode(TNode *&root, TNode *p)
{
	if (p == NULL)
		return 0;
	if (root == NULL)
	{
		root = p;
		return 1;
	}
	else if (root->Info > p->Info)
		return insertTNode(root->Left, p);
	else
		return insertTNode(root->Right, p);
	return 1;
}
// End: Create tree NLR

// Begin: Add x into tree by Recursion
int InsertTNode(TNode *&root, ItemType x) // hàm thêm 1 node vào cây bằng giá trị x
{
	if (root == NULL) // kiễm tra xem node có rỗng không
	{
		root = CreateTNode(x); // tạo và thêm node bằng giá trị x
		return 1;			   // thực hiện thành công
	}
	else if (root->Info > x)				// kiễm tra xem x có bé hơn giá trị của node đang có không
		return InsertTNode(root->Left, x);	// đệ qui vào node bên trái
	else if (root->Info < x)				// kiễm tra xem x có lớn hơn giá trị của node đang có không
		return InsertTNode(root->Right, x); // đệ qui vào node bên phải
	return 0;								// thực hiện không thành công
}
// End: Add x into tree by Recursion

// Begin: Create tree
void CreateTree(BTree &a, ItemType n)
{
	ItemType i, x;

	InitTree(a); // khởi tạo cây

	for (i = 1; i <= n; i++)
	{
		do
		{
			system("cls");
			printf("\nNhap gia tri phan tu: "); // nhập giá trị x
			scanf("%d", &x);					// gán giá trị đã nhập vào x
		} while (findTNode(a.root, x) != NULL); // kiểm tra giá trị x đã có trong cây chưa

		AddTNode(a.root, x); // thêm node đã tạo vào cây
	}
}
// End: Create tree

// Begin: 6 ways Traverse Tree

// Begin: Show Tree By TraverseNLR-1
void TraverseNLR(TNode *root) // Node - Left - Right
{
	if (root != NULL)
	{
		printf("%d ", root->Info);
		TraverseNLR(root->Left);
		TraverseNLR(root->Right);
	}
}
// End: Show Tree By TraverseNLR-1

// Begin: Show Tree By TraverseNRL-2
void TraverseNRL(TNode *root) // Node - Right - Left
{
	if (root != NULL)
	{
		printf("%d ", root->Info);
		TraverseNRL(root->Right);
		TraverseNRL(root->Left);
	}
}
// End: Show Tree By TraverseNRL-2

// Begin: Show Tree By TraverseLNR-3
void TraverseLNR(TNode *root) // Left - node - Right
{
	if (root != NULL)
	{
		TraverseLNR(root->Left);
		printf("%d ", root->Info);
		TraverseLNR(root->Right);
	}
}
// End: Show Tree By TraverseLNR-3

// Begin: Show Tree By TraverseRNL-4
void TraverseRNL(TNode *root) // Right - node - Left
{
	if (root != NULL)
	{
		TraverseRNL(root->Right);
		printf("%d ", root->Info);
		TraverseRNL(root->Left);
	}
}
// End: Show Tree By TraverseRNL-4

// Begin: Show Tree By TraverseLRN-5
void TraverseLRN(TNode *root) // Left - Right - node
{
	if (root != NULL)
	{
		TraverseLRN(root->Left);
		TraverseLRN(root->Right);
		printf("%d ", root->Info);
	}
}
// End: Show Tree By TraverseLRN-5

// Begin: Show Tree By TraverseRLN-6
void TraverseRLN(TNode *root) // Right - Left - node
{
	if (root != NULL)
	{
		TraverseRLN(root->Right);
		TraverseRLN(root->Left);
		printf("%d ", root->Info);
	}
}
// End: Show Tree By TraverseRLN-6

// End: 6 ways Traverse Tree

// Begin: Create Automatic tree
void CreateAutomaticTree(BTree &Bt, ItemType n)
{
	ItemType i, x;

	srand((unsigned int)time(NULL)); // hàm giúp không bị trùng lập khi sinh số ngẫu nhiên

	for (i = 1; i <= n; i++)
	{
		x = (rand() % 199) - 99;   // sinh số ngẫu nhiên cho biến x
		TNode *p = CreateTNode(x); // tạo node với giá trị x
		insertTNode(Bt.root, p);   // thêm node vào cây
	}
	TraverseNLR(Bt.root); // xuất cây theo node -> left -> right
	getch();
}
// End: Create Automatic tree

// Begin: Create tree with array a
void CreateTreefromArray(BTree &Bt, ItemType a[], int n)
{
	InitTree(Bt); // khởi tạo cây

	int i;
	for (i = 1; i <= n; i++)
	{
		TNode *p = CreateTNode(a[i]); // tạo node p bằng giá trị trong mãng a với vị trí i
		insertTNode(Bt.root, p);	  // thêm phần tử của mãng vào cây
	}
	TraverseNLR(Bt.root); // xuất cây
	getch();
}
// End: Create tree with array a

// Begin: delete node leaves
int findTNodeLeave(TNode *&root)
{
	if (root == NULL)
		return 0;
	if (root->Left == NULL && root->Right == NULL)
	{
		printf("%d ", root->Info);
	}
	findTNodeLeave(root->Left);
	findTNodeLeave(root->Right);
}

// End: delete node leaves

// Begin: Find Node replace
TNode *FindNodeReplace(TNode *&p)
{
	TNode *f = p;
	TNode *q = p->Right;
	while (q->Left != NULL)
	{
		f = q;
		q = q->Left;
	}
	p->Info = q->Info;
	if (f == q)
		f->Right = q->Right;
	else
		f->Left = q->Right;
	return q;
}
// End: Find Node replace

// Begin: Delete x in tree
int DeleteTNodeX(TNode *&root, ItemType x)
{
	if (root == NULL)
		return 0; // Cay rong tra ve 0
	if (root->Info > x)
	{
		return DeleteTNodeX(root->Left, x); // x < root -> de qui qua trai
	}
	else if (root->Info < x)
	{
		return DeleteTNodeX(root->Right, x); // x > root -> de qui qua phai
	}
	else // tim thay node chua gia tri x
	{
		TNode *p = root; // gan root vao Node p the mang

		if (root->Left == NULL)
		{
			root = root->Right; // cay con chi co nhanh phai
		}
		else if (root->Right == NULL)
		{
			root = root->Left; // cay con chi co nhanh trai
		}
		else // cay con co ca 2 nhanh
		{
			TNode *q = FindNodeReplace(p);
			delete q;
		}
		delete p; // xoa node the mang p
	}
}
// End: Delete x in tree

// Begin: Delete all tree
int DeleteBTree(TNode *&root)
{
	if (root == NULL)
		return 0;
	else
	{
		DeleteBTree(root->Left);
		DeleteBTree(root->Right);
		DeleteTNodeX(root, root->Info);
	}
}
// End: Delete all tree

// End: Create Tree and do work with tree

void Menu_1(BTree &a)
{
	ItemType f2;
	printf("\n0: Thoat");
	printf("\n1: Xuat Node -> Left -> Right");
	printf("\n2: Xuat Node -> Right -> Left");
	printf("\n3: Xuat Left -> Node -> Right");
	printf("\n4: Xuat Right -> Node ->Left ");
	printf("\n5: Xuat Left -> Right -> Node");
	printf("\n6: Xuat Right -> Left -> Node");
	do
	{
		printf("\n======================\nnhap lua chon: ");
		scanf("%d", &f2);

		switch (f2)
		{
		case 0:
			return;

		case 1:
			printf("\nXuat cay = Node -> Left -> Right: ");

			TraverseNLR(a.root);
			getch();
			break;

		case 2:
			printf("\nXuat cay  =  Node -> Right -> Left: ");

			TraverseNRL(a.root);
			getch();
			break;

		case 3:
			printf("\nXuat cay = Left -> Node -> Right: ");

			TraverseLNR(a.root);
			getch();
			break;

		case 4:
			printf("\nXuat cay = Right -> Node ->Left: ");

			TraverseRNL(a.root);
			getch();
			break;

		case 5:
			printf("\nXuat cay =  Left -> Right -> Node: ");

			TraverseLRN(a.root);
			getch();
			break;

		case 6:
			printf("\nXuat cay = Right -> Left -> Node: ");

			TraverseRLN(a.root);
			getch();
			break;
		default:
			printf("\nLua chon ko co!!\n\t\tVui long chon lai\n");
			getch();
			break;
		}
	} while (f2 != 0);
}

// Begin: MENU
void Menu()
{
	ItemType f, n, i, x, f1;
	TNode *s, *e;
	BTree a;
	ItemType a1[100];

	do
	{
		fflush(stdin);

		system("cls");
		printf("\tMenu");
		printf("\n0: Thoat chuong trinh");
		printf("\n1: Nhap va Xuat cay");
		printf("\n2: Tim phan tu x trong cay");
		printf("\n3: Them phan tu x vao cay");
		printf("\n4: Tao cay tu mang a");
		printf("\n5: Tao cay tu dong chua n so nguyen");
		printf("\n6: Xoa 1 phan tu trong cay");
		printf("\n=========================\nnhap lua chon: ");
		scanf("%d", &f);

		if (f == 1 || f == 2 || f == 3)
		{
			InitTree(a);

			system("cls");
			printf("\nnhap so luong node muon tao cay: ");
			scanf("%d", &n);
			CreateTree(a, n);
		}
		else if (f == 5)
		{
			InitTree(a);

			system("cls");
			printf("\nnhap n so nguyen: ");
			scanf("%d", &n);
		}
		else if (f == 6)
		{
			InitTree(a);

			system("cls");
			printf("\nnhap so luong node muon tao cay: ");
			scanf("%d", &n);
			CreateTree(a, n);
		}

		switch (f)
		{
		case 0:
			getch();
			return;

		case 1:
			Menu_1(a);
			break;

		case 2:
			system("cls");
			printf("\nNhap phan tu x can tim: ");
			scanf("%d", &x);

			if (findTNode(a.root, x) != NULL)
			{
				printf("\nCo node %d trong cay\n", x);
			}
			else
				printf("\nKhong co node %d trong cay\n", x);
			getch();
			break;

		case 3:
			do
			{
				system("cls");
				printf("\nNhap phan tu x can them: ");
				scanf("%d", &x);

				if (findTNode(a.root, x) != NULL)
				{
					printf("\nnode da co trong cay");
					getch();
				}
			} while (findTNode(a.root, x) != NULL);

			InsertTNode(a.root, x);

			printf("\nCay da duoc them phan tu x = %d la: ", x);
			TraverseNLR(a.root);
			getch();
			break;

		case 4:
			InitTree(a);

			fp = fopen("Array_a.txt", "r");

			fscanf(fp, "%d\n", &n);

			for (i = 1; i <= n; i++)
			{
				fscanf(fp, "%d ", &a1[i]);
			}
			fclose(fp);

			system("cls");
			printf("\nCay nhi phan tim kiem duoc tao boi mang A la: ");

			CreateTreefromArray(a, a1, n);
			break;

		case 5:
			system("cls");
			printf("\nCay nhi phan tim kiem duoc tao tu dong voi %d so nguyen  la: ", n);
			CreateAutomaticTree(a, n);
			break;

		case 6:
			do
			{
				system("cls");
				printf("\nCay nhi phan tiem kiem la: ");
				TraverseNLR(a.root);

				printf("\n============================\n0: Thoat");
				printf("\n1: Xoa node la");
				printf("\n2: Xoa 1 node x");
				printf("\n3: Xoa toan bo cay");
				printf("\n===================\nnhap lua chon: ");
				scanf("%d", &f1);

				if (f1 == 2)
				{
					do
					{
						system("cls");
						printf("\nnhap phan tu x can xoa: ");
						scanf("%d", &x);

						if (findTNode(a.root, x) == NULL)
						{
							printf("\nphan tu x ko co trong cay\n\tVui long nhap lai");
							getch();
						}
					} while (findTNode(a.root, x) == NULL);
				}

				switch (f1)
				{
				case 0:
					break;

				case 1:
					printf("\nNode la la: ");
					findTNodeLeave(a.root);

					do
					{
						printf("\nnhap phan tu x can xoa: ");
						scanf("%d", &x);
					} while (findTNode(a.root, x) == NULL);

					DeleteTNodeX(a.root, x);
					printf("\nCay da xoa node la la: ");
					TraverseNLR(a.root);
					getch();
					break;

				case 2:
					DeleteTNodeX(a.root, x);
					printf("\nCay da xoa node x = %d la: ", x);
					TraverseNLR(a.root);
					getch();
					break;

				case 3:
					DeleteBTree(a.root);
					printf("\nCay nhi phan tim kiem la: ");
					TraverseNLR(a.root);
					printf("\nCay rong");
					getch();
					break;

				default:
					printf("\nLua chon ko co!!\n\t\tVui long chon lai\n");
					getch();
					break;
				}
			} while (f1 != 0);
			break;

		default:
			printf("\nLua chon ko co!!\n\t\tVui long chon lai\n");
			getch();
			break;
		}
	} while (f != 0);
}
// End: MENU

// Begin: function main
int main()
{
	Menu();
}
// End: function main