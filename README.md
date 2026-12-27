<h1>Архиватор</h1>
<p>Программа, считывающая лог сервера баз данных. При заполнении буфера на 96% происходит удаление дубликатов и запись в новый файл, являющийся архивом</p>
<h3>Формат отдельного сообщения</h3>
<p>'час:минута узел connections load'</p>
<h3>Описание структуры Event</h3>
<p>h - час</p>
<p>m - минута</p>
<p>node - узел</p>
<p>connections - соединения</p>
<p>load - загрузка данных</p>
<h3>Регламент архивации</h3>
<p>Заполнение буфера на 96%</p>
<h3>Вариант задания - 3</h3>
<h2>Блок схемы функций</h2>
<h3>Event create_log(void)</h3>
<img width="450" height="908" alt="create_log" src="https://github.com/user-attachments/assets/3f2c13e4-83dd-47bd-9d74-c6229783ff57" />
<h3>Event rand_log(void)</h3>
<img width="300" height="900" alt="rand_log" src="https://github.com/user-attachments/assets/025ff6c6-20bd-4d7d-bcbf-8887df5b1510" />
<h3>int arch2file(Event* buffer, int buff_size)</h3>
<img width="470" height="1270" alt="arch2file" src="https://github.com/user-attachments/assets/a0098ad5-b095-4487-8e41-faeb7ea8845e" />
<h3>int rem_dupl(Event* buffer, int* buff_size)</h3>
<img width="490" height="1010" alt="rem_dupl" src="https://github.com/user-attachments/assets/2b48c1e9-28d5-4bd8-894e-57d3033fd344" />
<h3>int check_reg(Event* buffer, int* regulation, const int current)</h3>
<img width="380" height="650" alt="check_reg" src="https://github.com/user-attachments/assets/b6e6b146-e169-4e60-b08b-bf534c5a2239" />
<h3>int main(void)</h3>
<img width="1720" height="2010" alt="main" src="https://github.com/user-attachments/assets/180f10e7-51e9-4d3b-839d-1bd70ad0d327" />
