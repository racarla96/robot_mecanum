syms theta alfa l
syms m_b m_w w_r w_I d1 d2 I_b

B = [-(cos(theta)-sin(theta)) -(sin(theta)+cos(theta)) -sqrt(2)*l*sin((pi/4)-alfa); ...
     -(cos(theta)+sin(theta)) -(sin(theta)-cos(theta)) -sqrt(2)*l*sin((pi/4)-alfa); ...
       cos(theta)-sin(theta)    sin(theta)+cos(theta)  -sqrt(2)*l*sin((pi/4)-alfa); ...
       cos(theta)+sin(theta)    sin(theta)-cos(theta)  -sqrt(2)*l*sin((pi/4)-alfa);];

m11 = m_b + 4*(m_w + w_I/w_r^2);
m22 = m11;
m12 = 0;
m21 = 0;
m13 = m_b*( d1*sin(theta)+d2*cos(theta));
m31 = m_b*( d1*sin(theta)+d2*cos(theta));
m23 = m_b*(-d1*sin(theta)+d2*cos(theta));
m32 = m_b*(-d1*sin(theta)+d2*cos(theta));
m33 = m_b*(d1^2+d2^2)+I_b+8*(m_w+w_I/w_r^2)*l^2*(sin(pi/4-alfa))^2;

M = [m11 m12 m13; m21 m22 m23; m31 m32 m33]