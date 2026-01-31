function varargout = Ultrasonic_GUI(varargin)
% ULTRASONIC_GUI MATLAB code for Ultrasonic_GUI.fig
% This GUI is designed to interact with Arduino to read and plot distance sensor data.

% Initialization code
gui_Singleton = 1;
gui_State = struct('gui_Name',       mfilename, ...
                   'gui_Singleton',  gui_Singleton, ...
                   'gui_OpeningFcn', @Ultrasonic_GUI_OpeningFcn, ...
                   'gui_OutputFcn',  @Ultrasonic_GUI_OutputFcn, ...
                   'gui_LayoutFcn',  [] , ...
                   'gui_Callback',   []);
if nargin && ischar(varargin{1})
    gui_State.gui_Callback = str2func(varargin{1});
end

if nargout
    [varargout{1:nargout}] = gui_mainfcn(gui_State, varargin{:});
else
    gui_mainfcn(gui_State, varargin{:});
end

% --- Executes just before Ultrasonic_GUI is made visible.
function Ultrasonic_GUI_OpeningFcn(hObject, eventdata, handles, varargin)
handles.output = hObject;
handles.serialObj = serialport("COM6", 9600); % Arduino'ya bağlan
guidata(hObject, handles);

% --- Outputs from this function are returned to the command line.
function varargout = Ultrasonic_GUI_OutputFcn(hObject, eventdata, handles) 
varargout{1} = handles.output;

% --- Executes on button press in StartButton.
function StartButton_Callback(hObject, eventdata, handles)
serialObj = handles.serialObj;
axes(handles.axes1);
hold on;

% Sonsuz döngü ile verileri oku
setappdata(hObject, 'Stop', false);
while ~getappdata(hObject, 'Stop')
    write(serialObj, 'D', "char"); % Arduino'ya mesafe komutu gönder
    pause(0.1);
    distance = str2double(readline(serialObj)); % Arduino'dan mesafe verisini oku
    
    % Grafiği güncelle
    plot(now, distance, 'ro');
    datetick('x', 'HH:MM:SS');
    drawnow;
end

% --- Executes on button press in StopButton.
function StopButton_Callback(hObject, eventdata, handles)
setappdata(handles.StartButton, 'Stop', true);
