////u renderer.cpp i renderer.h
////za GLULOOKAT i za rotatecamera, zoomview i //CalculateCameraPosition
//#define _USE_MATH_DEFINES
//#include <cmath>
//
//double viewR = 10, eyex = 10, eyey = 10, eyez = 10;
//double centerx = 0, centery = 0, centerz = 0;
//double viewAngleXZ = 0, viewAngleXY = 0;
//float alpha = 0.0f, beta = 0.0f, gama = 0.0f, slide = 0.0f;
//
//UINT zaTeksture;
//
//
//gluLookAt(eyex, eyey, eyez, centerx, centery, centerz, 0, 1, 0);
//
////za rotiranje kamere zoom i proracun pozicije kamere:
//constexpr auto PI = 3.141592;
//#define TO_RAD(x) ( x * PI / 180 )
//
//void CGLRenderer::RotateCamera(double dX, double dY)
//{
//	viewAngleXZ += dX;
//
//	viewAngleXY += dY;
//	viewAngleXY = min(90, viewAngleXY);
//	viewAngleXY = max(-90, viewAngleXY);
//	CalculateCameraPosition();
//}
//
//void CGLRenderer::ZoomView(bool zoomIn)
//{
//	double sensitivity = 2;
//	viewR += zoomIn ? -sensitivity : sensitivity;
//	viewR = max(0.1, viewR);
//	CalculateCameraPosition();
//}
//
//void CGLRenderer::CalculateCameraPosition()
//{
//	double alpha = TO_RAD(viewAngleXY);
//	double beta = TO_RAD(viewAngleXZ);
//
//	eyex = viewR * cos(alpha) * cos(beta);
//	eyey = viewR * sin(alpha);
//	eyez = viewR * cos(alpha) * sin(beta);
//}
//
//void CGLRenderer::Reshape(CDC* pDC, int w, int h)
//{
//	wglMakeCurrent(pDC->m_hDC, m_hrc);
//	//---------------------------------
//	glViewport(0, 0, w, h);
//	glMatrixMode(GL_PROJECTION);
//	glLoadIdentity();
//	gluPerspective(45, (double)w / h, 0.1, 2000);//FOV je prvi broj
//	glMatrixMode(GL_MODELVIEW);
//	//---------------------------------
//	wglMakeCurrent(NULL, NULL);
//}
//
//void CGLRenderer::DrawScene(CDC* pDC)
//{
//	float stalakDiffuse[] = { 0.9, 0.9, 0.9, 1 };
//	float pozadinaDiffuse[] = { 0.5, 1, 1 };
//	wglMakeCurrent(pDC->m_hDC, m_hrc);
//	//---------------------------------
//	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
//	glLoadIdentity();
//	gluLookAt(eyex, eyey, eyez, centerx, centery, centerz, 0, 1, 0);
//	glEnable(GL_TEXTURE_2D);
//
//
//	glDisable(GL_TEXTURE_2D);
//	DrawAxes();           // ose bez teksture
//	glEnable(GL_TEXTURE_2D);
//
//	glFlush();
//	SwapBuffers(pDC->m_hDC);
//	//---------------------------------
//	wglMakeCurrent(NULL, NULL);
//}
//
//void CGLRenderer::PrepareScene(CDC* pDC)
//{
//	wglMakeCurrent(pDC->m_hDC, m_hrc);
//	//---------------------------------
//	glClearColor(0, 0, 0, 1);
//	glEnable(GL_DEPTH_TEST);
//
//	envTex = LoadTexture("Env.jpg");
//	SetLightningParams();
//	/*glEnable(GL_TEXTURE_2D);*/
//	//---------------------------------
//	wglMakeCurrent(NULL, NULL);
//}
//
//void CGLRenderer::SetMaterial(float diffuse[])
//{
//	GLfloat diffuse2[] = { 1, 1, 1, 1 };
//	GLfloat ambient[] = { diffuse[0] / 2, diffuse[1] / 2, diffuse[2] / 2, diffuse[3] / 2 };
//	GLfloat specular[] = { 1, 1, 1, 1 };
//	GLfloat emission[]{ 0, 0, 0, 1 };
//
//	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
//	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
//	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
//	glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
//	glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, 64);
//}
//
//
//
//void CGLRenderer::SetLightParams(int glLight)
//{
//	// Boja, intenzitet i pozicija svetla
//	GLfloat ambient[] = { .2, .2, .2, 1 };
//	GLfloat diffuse[] = { .9, .9, .9, 1 };
//	GLfloat specular[] = { .8, .8, .8, 1 };
//	GLfloat position[] = { 0, 0, 0, 1 };
//
//	glLightfv(glLight, GL_AMBIENT, ambient);
//	glLightfv(glLight, GL_DIFFUSE, diffuse);
//	glLightfv(glLight, GL_SPECULAR, specular);
//	glLightfv(glLight, GL_POSITION, position);
//
//	// Atenuacija
//	glLightf(glLight, GL_CONSTANT_ATTENUATION, 1);
//	glLightf(glLight, GL_LINEAR_ATTENUATION, 0.1);
//	glLightf(glLight, GL_QUADRATIC_ATTENUATION, 0.05);
//
//	// Spotlight
//	GLfloat direction[] = { 0, 0, -1 };
//
//	glLightfv(glLight, GL_SPOT_DIRECTION, direction);
//	glLightf(glLight, GL_SPOT_CUTOFF, 45.0);//ovde se menja vljd
//	glLightf(glLight, GL_SPOT_EXPONENT, 1.0);
//
//	glEnable(glLight);
//}
//
//void CGLRenderer::SetLightningParams()
//{
//	GLfloat global_ambient[] = { .3, .3, .3, 1 };
//	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);
//
//	glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);
//	glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
//
//	glEnable(GL_LIGHTING);
//}
//
//
//UINT CGLRenderer::LoadTexture(char* fileName)
//{
//	UINT texID;
//	DImage img;
//	img.Load(CString(fileName));
//	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
//	glGenTextures(1, &texID);
//	glBindTexture(GL_TEXTURE_2D, texID);
//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
//	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
//	gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA, img.Width(), img.Height(), GL_BGRA_EXT, GL_UNSIGNED_BYTE, img.GetDIBBits());
//	return texID;
//}
//
//
//void CGLRenderer::DrawAxes()
//{
//	glLineWidth(2.0);
//	glDisable(GL_TEXTURE_2D);
//
//	glBegin(GL_LINES);
//	glColor3f(0, 0, 1);
//	glVertex3f(0, 0, 0);
//	glVertex3f(50, 0, 0);
//
//	glColor3f(1, 0, 0);
//	glVertex3f(0, 0, 0);
//	glVertex3f(0, 50, 0);
//
//	glColor3f(0, 1, 0);
//	glVertex3f(0, 0, 0);
//	glVertex3f(0, 0, 50);
//
//	glEnd();
//}
//void CGLRenderer::DrawEnvCube(double a)
//{
//	glPushMatrix();
//	DrawCubeFace(a, m_texEnv[1]); // FRONT
//
//	glRotatef(90, 0, 1, 0);
//	DrawCubeFace(a, m_texEnv[2]); // LEFT
//
//	glRotatef(90, 0, 1, 0);
//	DrawCubeFace(a, m_texEnv[0]); // BACK
//
//	glRotatef(90, 0, 1, 0);
//	DrawCubeFace(a, m_texEnv[3]); // RIGHT
//
//	glRotatef(90, 1, 0, 0);
//	DrawCubeFace(a, m_texEnv[5]); // BOT
//
//	glRotatef(180, 1, 0, 0);
//	DrawCubeFace(a, m_texEnv[4]); // TOP
//
//	glPopMatrix();
//}
//
//void CGLRenderer::DrawCubeFace(double a, UINT tex)
//{
//	glBindTexture(GL_TEXTURE_2D, tex);
//
//	glBegin(GL_QUADS);
//	glColor3f(1.0, 1.0, 1.0);
//	{
//		glTexCoord2f(0, 0);
//		glVertex3f(-a / 2, a / 2, a / 2);
//
//		glTexCoord2f(1, 0);
//		glVertex3f(a / 2, a / 2, a / 2);
//
//		glTexCoord2f(1, 1);
//		glVertex3f(a / 2, -a / 2, a / 2);
//
//		glTexCoord2f(0, 1);
//		glVertex3f(-a / 2, -a / 2, a / 2);
//	}
//	glEnd();
//	glBindTexture(GL_TEXTURE_2D, 0);
//}
//void CGLRenderer::DrawCone(double r, double h, int nSeg, double texU, double texV, double texR)
//{
//
//	double alfa = 2 * 3.14 / nSeg;
//
//	glBegin(GL_TRIANGLE_FAN); // osnova
//
//	for (int i = 0; i < nSeg; i++)
//	{
//		glVertex3f(r * cos(i * alfa), 0, r * sin(i * alfa));
//	}
//
//	glEnd();
//
//	glBegin(GL_TRIANGLE_FAN); // omotac
//	glTexCoord2f(texU, texV);
//	glVertex3d(0.0, h, 0.0);
//	// pocetno teme, centralno, koje se spaja sa ostalima
//
//	for (int i = 0; i < nSeg + 1; i++)
//	{
//		double x = r * cos(i * alfa);
//		double y = 0;
//		double z = r * sin(i * alfa);
//
//		double tx = texR * x / r + texU;
//		double ty = texR * z / r + texV;
//
//		glTexCoord2f(tx, ty);
//		glVertex3d(x, y, z);
//	}
//	glEnd();
//
//}
//void CGLRenderer::DrawSphere(double r, int nSeg, double texU, double texV, double texR)
//{
//	double stepA = 2 * 3.14 / nSeg;
//	double stepB = 2 * 3.14 / nSeg;
//
//
//	glBegin(GL_QUAD_STRIP);
//	for (int i = 0; i <= nSeg / 2; i++) {//alfa ide do 180, od -90 do 90
//		for (int j = 0; j < nSeg; j++)
//		{
//
//			double x1 = r * cos(-90 + stepA * i) * cos(stepB * j);
//			double y1 = r r * sin(-90 + stepA * i);
//			double z1 = r * cos(-90 + stepA * i) * sin(stepB * j);
//
//			double x2 = r * cos(-90 + stepA * (i + 1)) * cos(stepB * j);
//			double y2 = r r * sin(-90 + stepA * (i + 1));
//			double z2 = r * cos(-90 + stepA * (i + 1)) * sin(stepB * j);
//
//
//			double tx1 = texR * x1 / r + texU;
//			double ty1 = texR * z1 / r + texV;
//			double tx2 = texR * x2 / r + texU;
//			double ty2 = texR * z2 / r + texV;
//
//
//			glTexCoord2f(tx1, ty1);
//			glVertex3d(x1, y1, z1);
//			glTexCoord2f(tx2, ty2);
//			glVertex3d(x2, y2, z2);
//
//		}
//	}
//	glEnd();
//}
//
//void CGLRenderer::DrawCylinder(double h, double r1, double r2, int nSeg, double texU, double texV, double texR)
//{
//
//	double alfa = 2 * 3.14 / nSeg;
//
//	glBegin(GL_TRIANGLE_FAN);
//	glTexCoord2f(texU, texV); // centar teksture
//	glVertex3f(0, 0, 0);
//
//	for (int i = 0; i <= nSeg; i++)
//	{
//		double ang = i * alfa;
//		double x = r1 * cos(ang);
//		double z = r1 * sin(ang);
//
//		double u = texU + (x / r1) * texR;
//		double v = texV + (z / r1) * texR;
//
//		glTexCoord2f(u, v);
//		glVertex3f(x, 0, z);
//	}
//	glEnd();
//
//	glBegin(GL_QUAD_STRIP);
//	for (int i = 0; i <= nSeg; i++)
//	{
//		double ang = i * alfa;
//		double x1 = r1 * cos(ang);
//		double z1 = r1 * sin(ang);
//		double x2 = r2 * cos(ang);
//		double z2 = r2 * sin(ang);
//
//		double u = (double)i / nSeg;  // ide od 0 do 1 oko cilindra
//
//		// donja tačka (y = 0)
//		glTexCoord2f(u, 0.0);
//		glVertex3f(x1, 0, z1);
//
//		// gornja tačka (y = h)
//		glTexCoord2f(u, 1.0);
//		glVertex3f(x2, h, z2);
//	}
//	glEnd();
//
//	glBegin(GL_TRIANGLE_FAN);
//	glTexCoord2f(texU, texV); // centar teksture
//	glVertex3f(0, 0, 0);
//
//	for (int i = 0; i <= nSeg; i++)
//	{
//		double ang = i * alfa;
//		double x = r2 * cos(ang);
//		double z = r2 * sin(ang);
//
//		double u = texU + (x / r2) * texR;
//		double v = texV + (z / r2) * texR;
//
//		glTexCoord2f(u, v);
//		glVertex3f(x, h, z);
//	}
//	glEnd();
//
//}
//
//
//// Kupa: visina h (vrh na y=h), baza r na y=0
//void DrawConeUV(double h, double r, int nSeg)
//{
//	const double dA = 2 * M_PI / nSeg;
//
//	// Omotač (fan sa vrha)
//	glBegin(GL_TRIANGLE_FAN);
//	// UV za vrh – stavi ga u vrh teksture (npr. u = 0.5, v = 0)
//	glTexCoord2f(0.5f, 0.0f);
//	glNormal3f(0, 1, 0);
//	glVertex3f(0, (float)h, 0);
//
//	for (int i = 0; i <= nSeg; ++i)
//	{
//		double a = i * dA;
//		double x = r * cos(a), z = r * sin(a);
//
//		// normala za bočnu str
//		double nx = cos(a), nz = sin(a);
//		glNormal3d(nx, r / h, nz); // blagi "nagnut" normal
//
//		glTexCoord2f((float)i / nSeg, 1.0f); // u oko, v=1 na obodu
//		glVertex3f((float)x, 0.0f, (float)z);
//	}
//	glEnd();
//
//	// Baza (disk)
//	glBegin(GL_TRIANGLE_FAN);
//	glNormal3f(0, -1, 0);
//	glTexCoord2f(0.5f, 0.5f); glVertex3f(0, 0, 0);
//	for (int i = 0; i <= nSeg; ++i)
//	{
//		double a = i * dA;
//		double x = r * cos(a), z = r * sin(a);
//		glTexCoord2f(0.5f + 0.5f * (x / r), 0.5f + 0.5f * (z / r));
//		glVertex3f((float)x, 0.0f, (float)z);
//	}
//	glEnd();
//}
//
//
//// Omotač: visina h duz +Y; donji poluprecnik r1 (y=0), gornji r2 (y=h).
//void DrawCylinderUV(double h, double r1, double r2, int nSeg)
//{
//	const double dA = 2 * M_PI / nSeg;
//
//	// Donja kapa (y=0)
//	glBegin(GL_TRIANGLE_FAN);
//	glNormal3f(0, -1, 0);
//	glTexCoord2f(0.5f, 0.5f); glVertex3f(0, 0, 0);
//	for (int i = 0; i <= nSeg; ++i)
//	{
//		double a = i * dA;
//		double x = r1 * cos(a), z = r1 * sin(a);
//		glTexCoord2f(0.5f + 0.5f * (x / r1), 0.5f + 0.5f * (z / r1));
//		glVertex3f((float)x, 0.0f, (float)z);
//	}
//	glEnd();
//
//	// Omotač
//	glBegin(GL_QUAD_STRIP);
//	for (int i = 0; i <= nSeg; ++i)
//	{
//		double a = i * dA;
//		double c = cos(a), s = sin(a);
//		double x1 = r1 * c, z1 = r1 * s;
//		double x2 = r2 * c, z2 = r2 * s;
//
//		// aproks normalama po obodu (bez nagiba): (c,0,s)
//		glNormal3d(c, 0, s);
//		glTexCoord2f((float)i / nSeg, 0.0f); glVertex3f((float)x1, 0.0f, (float)z1);
//		glTexCoord2f((float)i / nSeg, 1.0f); glVertex3f((float)x2, (float)h, (float)z2);
//	}
//	glEnd();
//
//	// Gornja kapa (y=h)
//	glBegin(GL_TRIANGLE_FAN);
//	glNormal3f(0, 1, 0);
//	glTexCoord2f(0.5f, 0.5f); glVertex3f(0, (float)h, 0);
//	for (int i = 0; i <= nSeg; ++i)
//	{
//		double a = -i * dA; // CW/CCW da zadrži winding kad gledaš odozgo
//		double x = r2 * cos(a), z = r2 * sin(a);
//		glTexCoord2f(0.5f + 0.5f * (x / r2), 0.5f + 0.5f * (z / r2));
//		glVertex3f((float)x, (float)h, (float)z);
//	}
//	glEnd();
//}
//
//
//// nLat = broj pojaseva nLon = broj meridijana 
//void DrawSphereUV(double r, int nLat, int nLon)
//{
//	const double dPhi = M_PI / nLat;       // 0 .. π   (latituda od juž. do sev. pola)
//	const double dTheta = 2 * M_PI / nLon;     // 0 .. 2π  (longituda oko Y ose)
//
//	for (int i = 0; i < nLat; ++i)
//	{
//		double phi0 = i * dPhi;          // od 0 (jug) ka π (sever)
//		double phi1 = (i + 1) * dPhi;
//
//		glBegin(GL_QUAD_STRIP);
//		for (int j = 0; j <= nLon; ++j)
//		{
//			double th = j * dTheta;
//
//			// prva lat traka (phi0)
//			double x0 = r * sin(phi0) * cos(th);
//			double y0 = r * cos(phi0);
//			double z0 = r * sin(phi0) * sin(th);
//			// druga lat traka (phi1)
//			double x1 = r * sin(phi1) * cos(th);
//			double y1 = r * cos(phi1);
//			double z1 = r * sin(phi1) * sin(th);
//
//			// normale (za savršenu sferu = normalizovan vektor iz centra)
//			glNormal3d(x0 / r, y0 / r, z0 / r);
//			glTexCoord2f((float)j / nLon, 1.0f - (float)i / nLat);
//			glVertex3d(x0, y0, z0);
//
//			glNormal3d(x1 / r, y1 / r, z1 / r);
//			glTexCoord2f((float)j / nLon, 1.0f - (float)(i + 1) / nLat);
//			glVertex3d(x1, y1, z1);
//		}
//		glEnd();
//	}
//}
//
////////////////////////VIEW.h i view.cpp
//bool  m_dragging = false;
//CPoint m_lastPos{};
//
//
//void CGLKView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
//{
//	switch (nChar)
//	{
//	case VK_RIGHT:
//		m_glRenderer.RotateCamera(-5, 0);
//		break;
//	case VK_LEFT:
//		m_glRenderer.RotateCamera(5, 0);
//		break;
//	case VK_UP:
//		m_glRenderer.RotateCamera(0, 5);
//		break;
//	case VK_DOWN:
//		m_glRenderer.RotateCamera(0, -5);
//		break;
//	case 'A':
//		m_glRenderer.ZoomView(true);
//		break;
//	case 'S':
//		m_glRenderer.ZoomView(false);
//		break;
//	case 'T':
//		//if (m_glRenderer.alpha <= 0) break;
//
//		m_glRenderer.alpha -= 5;
//		break;
//	case 'Y':
//		//if (m_glRenderer.alpha >= 30) break;
//
//		m_glRenderer.alpha += 5;
//		break;
//	case 'Q':
//		if (m_glRenderer.gama <= 0) break;
//
//		m_glRenderer.gama -= 5;
//		break;
//	case 'W':
//		if (m_glRenderer.gama >= 30) break;
//
//		m_glRenderer.gama += 5;
//		break;
//	case 'E':
//		if (m_glRenderer.beta <= -30) break;
//
//		m_glRenderer.beta -= 5;
//		break;
//	case 'R':
//		if (m_glRenderer.beta >= 30) break;
//
//		m_glRenderer.beta += 5;
//		break;
//	case 'U':
//		if (m_glRenderer.slide <= -0.1) break;
//
//		m_glRenderer.slide -= 0.05;
//		break;
//	case 'I':
//		if (m_glRenderer.slide >= 0.4) break;
//
//		m_glRenderer.slide += 0.05;
//		break;
//
//	}
//	Invalidate();
//
//	CView::OnKeyDown(nChar, nRepCnt, nFlags);
//}
//
//void CGLKView::OnLButtonDown(UINT nFlags, CPoint point)
//{
//	m_dragging = true;
//	m_lastPos = point;
//
//	CView::OnLButtonDown(nFlags, point);
//}
//
//void CGLKView::OnLButtonUp(UINT nFlags, CPoint point)
//{
//	m_dragging = false;
//
//	CView::OnLButtonUp(nFlags, point);
//}
//
//void CGLKView::OnMouseMove(UINT nFlags, CPoint point)
//{
//	if (m_dragging)
//	{
//		double dX = point.x - m_lastPos.x;
//		double dY = point.y - m_lastPos.y;
//
//		double sens = 1.0 / 5.0;
//
//		m_glRenderer.RotateCamera(dX * sens, dY * sens);
//	}
//	m_lastPos = point;
//	Invalidate();
//
//	CView::OnMouseMove(nFlags, point);
//}
//
//BOOL CGLKView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
//{
//	m_glRenderer.ZoomView(zDelta > 0);
//	Invalidate();
//
//	return CView::OnMouseWheel(nFlags, zDelta, pt);
//}
//
//
//ON_WM_KEYDOWN()
//ON_WM_LBUTTONDOWN()
//ON_WM_LBUTTONUP()
//ON_WM_MOUSEMOVE()
//ON_WM_MOUSEWHEEL()